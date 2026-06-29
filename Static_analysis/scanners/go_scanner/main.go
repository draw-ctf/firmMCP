package main

import (
	"bytes"
	"encoding/json"
	"errors"
	"flag"
	"fmt"
	"io/fs"
	"os"
	"path/filepath"
	"regexp"
	"runtime"
	"sort"
	"strings"
	"sync"

	"gopkg.in/yaml.v3"
)

type rawRule struct { // 原始规则结构体
	ID       string
	Message  string
	Severity string
	Root     map[string]any
}

type finding struct { // 扫描结果结构体
	CheckID string `json:"check_id"`
	Path    string `json:"path"`
	Start   struct {
		Line int `json:"line"`
	} `json:"start"`
	Extra struct {
		Severity      string `json:"severity"`
		Message       string `json:"message"`
		Lines         string `json:"lines"`
		DangerousFunc string `json:"dangerous_func,omitempty"`
		Score         int    `json:"score,omitempty"`
	} `json:"extra"`
}

type output struct { // 输出结构体
	Results []finding `json:"results"`
}

type callRule struct {
	ID       string
	Message  string
	Severity string
}

type callRegexRule struct {
	ID       string
	Message  string
	Severity string
	Re       *regexp.Regexp
}

type argRegexRule struct {
	ID       string
	Message  string
	Severity string
	Func     string
	ArgIndex int
	Re       *regexp.Regexp
}

type keywordRule struct {
	ID       string
	Message  string
	Severity string
	Needle   string
}

type matchPlan struct {
	ExactCalls         map[string][]callRule
	CallRegex          []callRegexRule
	ArgRegex           map[string][]argRegexRule
	KeywordRules       []keywordRule
	KeywordByFirstByte map[byte][]keywordRule
}

var (
	callRe        = regexp.MustCompile(`\b([A-Za-z_][A-Za-z0-9_]*)\s*\(`)
	leadingCastRe = regexp.MustCompile(`^\(\s*(?:const\s+)?[a-zA-Z_][a-zA-Z0-9_\s\*]*\)\s*`)
)

func main() {
	var (
		target     string
		rulesDir   string
		engine     string
		severity   string
		excludeCSV string
		minScore   int
		preset     string
		groupBy    string
		jsonOut    bool
		workers    int
	)

	flag.StringVar(&target, "target", "", "")
	flag.StringVar(&rulesDir, "rules", "", "规则目录(默认自动探测 ../rule 或 Static_Vulnerability_Scanning/rule)")
	flag.StringVar(&engine, "engine", "go", "扫描引擎(仅支持 go)")
	flag.StringVar(&severity, "severity", "", "最小告警级别: INFO/WARNING/ERROR")
	flag.StringVar(&excludeCSV, "exclude", "", "排除规则关键词(逗号分隔，匹配 rule id 子串)")
	flag.IntVar(&minScore, "min-score", -1, "仅输出 score >= N 的结果")
	flag.StringVar(&preset, "preset", "", "预设过滤: quick 或 balanced")
	flag.StringVar(&groupBy, "group", "file", "输出分组: file/function/dir/line/api")
	flag.BoolVar(&jsonOut, "json", false, "输出 JSON(便于后续处理)")
	flag.IntVar(&workers, "workers", 0, "并发 worker 数(默认=CPU核数)")
	flag.Parse()

	if target == "" && flag.NArg() > 0 {
		target = flag.Arg(0)
	}
	if target == "" {
		fatal("missing target path")
	}

	engine = strings.ToLower(strings.TrimSpace(engine))
	if engine != "" && engine != "go" {
		fatal("only --engine go is supported")
	}

	if strings.TrimSpace(rulesDir) == "" {
		rulesDir = defaultRulesDir()
	}
	if strings.TrimSpace(rulesDir) == "" {
		fatal("missing rules directory; pass --rules")
	}

	if workers <= 0 {
		workers = max(1, runtime.GOMAXPROCS(0))
	}

	absTarget, err := filepath.Abs(target)
	if err == nil {
		target = absTarget
	}
	absRules, err := filepath.Abs(rulesDir)
	if err == nil {
		rulesDir = absRules
	}

	if _, err := os.Stat(target); err != nil {
		fatal(fmt.Sprintf("target path does not exist: %s", target))
	}
	if st, err := os.Stat(rulesDir); err != nil || !st.IsDir() {
		fatal(fmt.Sprintf("rules path does not exist or is not a directory: %s", rulesDir))
	}

	excludeList := normalizeKeywordsCSV(excludeCSV)
	groupBy = normalizeGroupBy(groupBy)
	severity = strings.ToUpper(strings.TrimSpace(severity))
	preset = strings.ToLower(strings.TrimSpace(preset))

	if preset == "quick" || preset == "balanced" {
		if severity == "" {
			severity = "WARNING"
		}
		if preset == "quick" {
			excludeList = mergeKeywordLists(excludeList, []string{
				"interesting-api-calls",
				"integer-truncation",
				"signed-unsigned-conversion",
				"typos",
			})
			if minScore < 0 {
				minScore = 30
			}
		} else {
			excludeList = mergeKeywordLists(excludeList, []string{
				"interesting-api-calls",
				"typos",
			})
			if minScore < 0 {
				minScore = 30
			}
		}
	}

	rules, err := loadRules(rulesDir)
	if err != nil {
		fatal(err.Error())
	}

	plan, err := buildPlan(rules)
	if err != nil {
		fatal(err.Error())
	}

	files, err := collectFiles(target)
	if err != nil {
		fatal(err.Error())
	}

	results := scanFiles(plan, files, workers)
	items := flattenAndFilter(results, severity, excludeList)
	if minScore >= 0 {
		items = filterByMinScore(items, minScore)
	}

	if jsonOut {
		final := make([]finding, 0, len(items))
		for _, it := range items {
			f := it.Finding
			f.Extra.Score = it.Score
			final = append(final, f)
		}
		sort.Slice(final, func(i, j int) bool {
			if final[i].Extra.Score != final[j].Extra.Score {
				return final[i].Extra.Score > final[j].Extra.Score
			}
			if final[i].Path != final[j].Path {
				return final[i].Path < final[j].Path
			}
			if final[i].Start.Line != final[j].Start.Line {
				return final[i].Start.Line < final[j].Start.Line
			}
			return final[i].CheckID < final[j].CheckID
		})
		enc := json.NewEncoder(os.Stdout)
		enc.SetEscapeHTML(false)
		_ = enc.Encode(output{Results: final})
		return
	}

	printFindings(items, groupBy)
}

func oneLine(s string) string {
	s = strings.TrimSpace(s)
	s = strings.ReplaceAll(s, "\r", " ")
	s = strings.ReplaceAll(s, "\n", " ")
	for strings.Contains(s, "  ") {
		s = strings.ReplaceAll(s, "  ", " ")
	}
	return s
}

type scoredItem struct {
	Score   int
	Path    string
	Line    int
	RuleID  string
	Message string
	Finding finding
}

func normalizeKeywordsCSV(value string) []string {
	value = strings.TrimSpace(value)
	if value == "" {
		return nil
	}
	parts := strings.Split(value, ",")
	var out []string
	for _, p := range parts {
		p = strings.ToLower(strings.TrimSpace(p))
		if p == "" {
			continue
		}
		out = append(out, p)
	}
	return dedupStrings(out)
}

func mergeKeywordLists(a, b []string) []string {
	merged := append([]string{}, a...)
	merged = append(merged, b...)
	return dedupStrings(merged)
}

func dedupStrings(in []string) []string {
	seen := make(map[string]struct{})
	var out []string
	for _, s := range in {
		if _, ok := seen[s]; ok {
			continue
		}
		seen[s] = struct{}{}
		out = append(out, s)
	}
	return out
}

func defaultRulesDir() string {
	cwd, err := os.Getwd()
	if err != nil {
		return ""
	}
	candidates := []string{
		filepath.Join(cwd, "Static_Vulnerability_Scanning", "rule"),
		filepath.Join(cwd, "rule"),
		filepath.Join(cwd, "..", "rule"),
	}
	for _, p := range candidates {
		if st, err := os.Stat(p); err == nil && st.IsDir() {
			return p
		}
	}
	return ""
}

func severityRank(value string) int {
	switch strings.ToUpper(strings.TrimSpace(value)) {
	case "ERROR":
		return 3
	case "WARNING":
		return 2
	case "INFO":
		return 1
	default:
		return 0
	}
}

func normalizeGroupBy(value string) string {
	v := strings.ToLower(strings.TrimSpace(value))
	switch v {
	case "function", "func":
		return "function"
	case "api", "apis":
		return "api"
	case "file", "line", "dir", "directory":
		return v
	default:
		return "file"
	}
}

func shouldExclude(ruleID string, excludeKeywords []string) bool {
	rid := strings.ToLower(strings.TrimSpace(ruleID))
	for _, kw := range excludeKeywords {
		if kw == "" {
			continue
		}
		if strings.Contains(rid, kw) {
			return true
		}
	}
	return false
}

func extractCallArgs(lineLower, fnLower string) ([]string, bool) {
	findStart := func() (int, int) {
		searchFrom := 0
		for {
			idx := strings.Index(lineLower[searchFrom:], fnLower)
			if idx < 0 {
				return -1, -1
			}
			idx += searchFrom

			if idx > 0 {
				prev := lineLower[idx-1]
				if (prev >= 'a' && prev <= 'z') || (prev >= '0' && prev <= '9') || prev == '_' {
					searchFrom = idx + len(fnLower)
					continue
				}
			}

			j := idx + len(fnLower)
			for j < len(lineLower) && (lineLower[j] == ' ' || lineLower[j] == '\t') {
				j++
			}
			if j < len(lineLower) && lineLower[j] == '(' {
				return idx, j + 1
			}
			searchFrom = idx + len(fnLower)
		}
	}

	_, i := findStart()
	if i < 0 {
		return nil, false
	}

	depth := 1
	inStr := byte(0)
	esc := false
	start := i

	for ; i < len(lineLower); i++ {
		c := lineLower[i]
		if inStr != 0 {
			if esc {
				esc = false
				continue
			}
			if c == '\\' {
				esc = true
				continue
			}
			if c == inStr {
				inStr = 0
			}
			continue
		}
		if c == '"' || c == '\'' {
			inStr = c
			continue
		}
		if c == '(' {
			depth++
			continue
		}
		if c == ')' {
			depth--
			if depth == 0 {
				break
			}
			continue
		}
	}

	if depth != 0 || i <= start {
		return nil, false
	}

	argText := lineLower[start:i]
	var args []string
	last := 0
	depth = 0
	inStr = 0
	esc = false

	for j := 0; j < len(argText); j++ {
		c := argText[j]
		if inStr != 0 {
			if esc {
				esc = false
				continue
			}
			if c == '\\' {
				esc = true
				continue
			}
			if c == inStr {
				inStr = 0
			}
			continue
		}
		if c == '"' || c == '\'' {
			inStr = c
			continue
		}
		if c == '(' {
			depth++
			continue
		}
		if c == ')' {
			if depth > 0 {
				depth--
			}
			continue
		}
		if c == ',' && depth == 0 {
			args = append(args, strings.TrimSpace(argText[last:j]))
			last = j + 1
		}
	}
	args = append(args, strings.TrimSpace(argText[last:]))
	return args, true
}

func hasStringFormatSpecifier(fmtLiteral string) bool {
	s := fmtLiteral
	for i := 0; i < len(s); i++ {
		if s[i] != '%' {
			continue
		}
		if i+1 < len(s) && s[i+1] == '%' {
			i++
			continue
		}

		j := i + 1
		start := j
		for j < len(s) && s[j] >= '0' && s[j] <= '9' {
			j++
		}
		if j < len(s) && j > start && s[j] == '$' {
			j++
		} else {
			j = i + 1
		}

		for j < len(s) {
			c := s[j]
			if c == '#' || c == '0' || c == '-' || c == ' ' || c == '+' || c == '\'' || c == 'i' {
				j++
				continue
			}
			break
		}
		for j < len(s) {
			c := s[j]
			if (c >= '0' && c <= '9') || c == '*' {
				j++
				continue
			}
			break
		}
		if j < len(s) && s[j] == '.' {
			j++
			for j < len(s) {
				c := s[j]
				if (c >= '0' && c <= '9') || c == '*' {
					j++
					continue
				}
				break
			}
		}
		if j < len(s) {
			if s[j] == 'h' {
				if j+1 < len(s) && s[j+1] == 'h' {
					j += 2
				} else {
					j++
				}
			} else if s[j] == 'l' {
				if j+1 < len(s) && s[j+1] == 'l' {
					j += 2
				} else {
					j++
				}
			} else if s[j] == 'j' || s[j] == 'z' || s[j] == 't' || s[j] == 'l' || s[j] == 'q' || s[j] == 'w' || s[j] == 'i' {
				j++
			}
		}

		if j < len(s) && s[j] == 's' {
			return true
		}
		if j > i {
			i = j
		}
	}
	return false
}

func shouldDowngradePrintfScore(lineLower string) (bool, bool) {
	type spec struct {
		fn       string
		fmtIndex int
		unbound  bool
	}
	candidates := []spec{
		{fn: "sprintf", fmtIndex: 1, unbound: true},
		{fn: "vsprintf", fmtIndex: 1, unbound: true},
		{fn: "snprintf", fmtIndex: 2, unbound: false},
		{fn: "vsnprintf", fmtIndex: 2, unbound: false},
		{fn: "printf", fmtIndex: 0, unbound: false},
		{fn: "vprintf", fmtIndex: 0, unbound: false},
		{fn: "fprintf", fmtIndex: 1, unbound: false},
		{fn: "vfprintf", fmtIndex: 1, unbound: false},
	}

	for _, c := range candidates {
		if !strings.Contains(lineLower, c.fn+"(") {
			continue
		}
		args, ok := extractCallArgs(lineLower, c.fn)
		if !ok || c.fmtIndex < 0 || c.fmtIndex >= len(args) {
			continue
		}
		arg := strings.TrimSpace(args[c.fmtIndex])
		if len(arg) < 2 || arg[0] != '"' || arg[len(arg)-1] != '"' {
			continue
		}
		fmtLit := arg[1 : len(arg)-1]
		if !hasStringFormatSpecifier(fmtLit) {
			return true, c.unbound
		}
	}
	return false, false
}

func stripOuterParens(expr string) string {
	e := strings.TrimSpace(expr)
	for {
		if len(e) < 2 || e[0] != '(' || e[len(e)-1] != ')' {
			return e
		}
		depth := 0
		inStr := byte(0)
		esc := false
		closedAtEnd := false
		for i := 0; i < len(e); i++ {
			c := e[i]
			if inStr != 0 {
				if esc {
					esc = false
					continue
				}
				if c == '\\' {
					esc = true
					continue
				}
				if c == inStr {
					inStr = 0
				}
				continue
			}
			if c == '"' || c == '\'' {
				inStr = c
				continue
			}
			if c == '(' {
				depth++
				continue
			}
			if c == ')' {
				depth--
				if depth == 0 && i == len(e)-1 {
					closedAtEnd = true
				}
			}
		}
		if !closedAtEnd || depth != 0 {
			return e
		}
		e = strings.TrimSpace(e[1 : len(e)-1])
	}
}

func stripLeadingCasts(expr string) string {
	e := strings.TrimSpace(expr)
	for {
		loc := leadingCastRe.FindStringIndex(e)
		if loc == nil || loc[0] != 0 {
			return e
		}
		e = strings.TrimSpace(e[loc[1]:])
	}
}

func isStringLiteralExpr(expr string) bool {
	e := stripOuterParens(expr)
	e = stripLeadingCasts(e)
	e = stripOuterParens(e)
	e = strings.TrimSpace(e)
	if e == "" {
		return false
	}
	if strings.HasPrefix(e, "\"") {
		return true
	}
	for _, prefix := range []string{"l\"", "u\"", "u8\""} {
		if strings.HasPrefix(e, prefix) {
			return true
		}
	}
	return false
}

func isHighConfidenceBoundExpr(expr string) bool {
	e := strings.TrimSpace(expr)
	if e == "" {
		return false
	}
	if strings.Contains(e, "sizeof(") {
		return true
	}
	for i := 0; i < len(e); i++ {
		if e[i] < '0' || e[i] > '9' {
			return false
		}
	}
	return true
}

func extractNthArgAt(line string, openPos int, target int) (string, bool) {
	if target < 0 {
		return "", false
	}
	if openPos < 0 || openPos >= len(line) || line[openPos] != '(' {
		return "", false
	}

	parenDepth := 1
	bracketDepth := 0
	braceDepth := 0
	inStr := byte(0)
	esc := false

	argStart := openPos + 1
	argIndex := 0

	for i := openPos + 1; i < len(line); i++ {
		c := line[i]
		if inStr != 0 {
			if esc {
				esc = false
				continue
			}
			if c == '\\' {
				esc = true
				continue
			}
			if c == inStr {
				inStr = 0
			}
			continue
		}

		if c == '"' || c == '\'' {
			inStr = c
			continue
		}

		switch c {
		case '(':
			parenDepth++
		case ')':
			parenDepth--
			if parenDepth == 0 {
				if argIndex == target {
					return line[argStart:i], true
				}
				return "", false
			}
		case '[':
			bracketDepth++
		case ']':
			if bracketDepth > 0 {
				bracketDepth--
			}
		case '{':
			braceDepth++
		case '}':
			if braceDepth > 0 {
				braceDepth--
			}
		case ',':
			if parenDepth == 1 && bracketDepth == 0 && braceDepth == 0 {
				if argIndex == target {
					return line[argStart:i], true
				}
				argIndex++
				argStart = i + 1
			}
		}
	}

	return "", false
}

func computeScore(f finding) int {
	sev := strings.ToUpper(strings.TrimSpace(f.Extra.Severity))
	ruleID := strings.ToLower(strings.TrimSpace(f.CheckID))
	msg := strings.ToLower(strings.TrimSpace(f.Extra.Message))
	lines := strings.ToLower(strings.TrimSpace(f.Extra.Lines))

	score := 0
	switch sev {
	case "ERROR":
		score += 80
	case "WARNING":
		score += 40
	case "INFO":
		score += 10
	default:
		score += 20
	}

	priority := 0
	if strings.Contains(ruleID, "command-injection") || strings.Contains(msg, "command-injection") ||
		strings.Contains(lines, "system(") || strings.Contains(lines, "popen(") ||
		strings.Contains(lines, "execl(") || strings.Contains(lines, "execle(") ||
		strings.Contains(lines, "execlp(") || strings.Contains(lines, "execv(") ||
		strings.Contains(lines, "execve(") || strings.Contains(lines, "execvp(") ||
		strings.Contains(lines, "posix_spawn(") {
		priority = maxInt(priority, 300)
	}
	if strings.Contains(ruleID, "write-into-stack-buffer") ||
		strings.Contains(ruleID, "overflow") ||
		strings.Contains(ruleID, "off-by-one") ||
		strings.Contains(ruleID, "format-string") ||
		strings.Contains(msg, "overflow") ||
		strings.Contains(msg, "format-string") {
		priority = maxInt(priority, 220)
	}
	if strings.Contains(ruleID, "use-after-free") || strings.Contains(ruleID, "double-free") ||
		strings.Contains(msg, "use-after-free") || strings.Contains(msg, "double-free") {
		priority = maxInt(priority, 200)
	}
	score += priority

	hasStrongTag := false
	highSignalStrong := []string{
		"command-injection",
		"format-string",
		"use-after-free",
		"double-free",
		"off-by-one",
		"write-into-stack-buffer",
		"overflow",
	}
	for _, kw := range highSignalStrong {
		if strings.Contains(ruleID, kw) || strings.Contains(msg, kw) {
			score += 30
			hasStrongTag = true
			break
		}
	}

	highSignalWeak := []string{
		"strcpy",
		"strcat",
		"sprintf",
		"vsprintf",
		"gets",
	}
	for _, kw := range highSignalWeak {
		if strings.Contains(ruleID, kw) || strings.Contains(msg, kw) {
			score += 15
			break
		}
	}

	if strings.Contains(lines, "system(") || strings.Contains(lines, "popen(") {
		score += 40
	}
	for _, x := range []string{"strcpy(", "strcat(", "sprintf(", "vsprintf(", "gets("} {
		if strings.Contains(lines, x) {
			score += 25
			break
		}
	}

	boundedDeduct := func(fnLower string, args []string, ok bool) int {
		deduct := 15
		if fnLower == "snprintf" {
			if ok && len(args) >= 2 && isHighConfidenceBoundExpr(args[1]) {
				deduct = 30
			}
		} else if fnLower == "memcpy" {
			if ok && len(args) >= 3 && isHighConfidenceBoundExpr(args[2]) {
				deduct = 30
			}
		}
		if hasStrongTag {
			return maxInt(5, deduct/3)
		}
		return deduct
	}

	appliedLowRisk := false
	for _, fn := range []string{"snprintf", "memcpy"} {
		if strings.Contains(lines, fn+"(") || strings.Contains(ruleID, fn) || strings.Contains(msg, fn) {
			args, ok := extractCallArgs(lines, fn)
			score -= boundedDeduct(fn, args, ok)
			appliedLowRisk = true
			break
		}
	}
	if appliedLowRisk && strings.Contains(lines, "sprintf(") {
		score += 10
	}

	noisy := []string{
		"interesting-api-calls",
		"integer-truncation",
		"signed-unsigned-conversion",
		"typos",
	}
	for _, kw := range noisy {
		if strings.Contains(ruleID, kw) {
			score -= 30
			break
		}
	}

	if score < 0 {
		score = 0
	}

	if ok, unbound := shouldDowngradePrintfScore(lines); ok {
		deduct := 80
		if strings.Contains(ruleID, "format-string") || strings.Contains(msg, "format-string") {
			deduct += 40
		}
		if unbound {
			deduct += 40
		}
		score -= deduct
		if score < 0 {
			score = 0
		}
	}

	return score
}

func flattenAndFilter(results []finding, severityFilter string, excludeRules []string) []scoredItem {
	var out []scoredItem
	seen := make(map[string]struct{})
	minRank := 0
	if strings.TrimSpace(severityFilter) != "" {
		minRank = severityRank(severityFilter)
	}

	for _, f := range results {
		ruleID := strings.TrimSpace(f.CheckID)
		msg := strings.TrimSpace(f.Extra.Message)
		sev := strings.ToUpper(strings.TrimSpace(f.Extra.Severity))
		if minRank > 0 && severityRank(sev) < minRank {
			continue
		}
		if len(excludeRules) > 0 && shouldExclude(ruleID, excludeRules) {
			continue
		}

		path := f.Path
		line := f.Start.Line
		sig := fmt.Sprintf("%s:%d:%s:%s", path, line, strings.ToLower(ruleID), strings.ToLower(msg))
		if _, ok := seen[sig]; ok {
			continue
		}
		seen[sig] = struct{}{}

		score := computeScore(f)
		out = append(out, scoredItem{
			Score:   score,
			Path:    path,
			Line:    line,
			RuleID:  ruleID,
			Message: msg,
			Finding: f,
		})
	}

	return out
}

func filterByMinScore(items []scoredItem, minScore int) []scoredItem {
	if minScore <= 0 {
		return items
	}
	out := items[:0]
	for _, it := range items {
		if it.Score >= minScore {
			out = append(out, it)
		}
	}
	return out
}

func printFindings(items []scoredItem, groupBy string) {
	if len(items) == 0 {
		fmt.Println("No findings.")
		return
	}

	switch groupBy {
	case "line":
		printByLine(items)
	case "dir", "directory":
		printByDir(items)
	case "function":
		printByFunction(items)
	case "api":
		printByAPI(items)
	default:
		printByFile(items)
	}
}

func loadRules(rulesDir string) ([]rawRule, error) {
	entries, err := os.ReadDir(rulesDir)
	if err != nil {
		return nil, err
	}

	var files []string
	for _, e := range entries {
		if e.IsDir() {
			continue
		}
		name := strings.ToLower(e.Name())
		if strings.HasSuffix(name, ".yml") || strings.HasSuffix(name, ".yaml") {
			files = append(files, filepath.Join(rulesDir, e.Name()))
		}
	}
	sort.Strings(files)

	var out []rawRule
	for _, p := range files {
		b, err := os.ReadFile(p)
		if err != nil {
			return nil, err
		}
		var root map[string]any
		if err := yaml.Unmarshal(b, &root); err != nil {
			return nil, fmt.Errorf("parse %s: %w", p, err)
		}
		rulesAny, ok := root["rules"]
		if !ok {
			continue
		}
		ruleList, ok := rulesAny.([]any)
		if !ok {
			continue
		}
		for _, item := range ruleList {
			m, ok := item.(map[string]any)
			if !ok {
				continue
			}
			id, _ := m["id"].(string)
			msg, _ := m["message"].(string)
			sev, _ := m["severity"].(string)
			out = append(out, rawRule{
				ID:       id,
				Message:  msg,
				Severity: sev,
				Root:     m,
			})
		}
	}
	return out, nil
}

func buildPlan(rules []rawRule) (matchPlan, error) {
	plan := matchPlan{
		ExactCalls: make(map[string][]callRule),
		ArgRegex:   make(map[string][]argRegexRule),
	}

	for _, r := range rules {
		if strings.TrimSpace(r.ID) == "" {
			continue
		}
		msg := strings.TrimSpace(r.Message)
		sev := strings.TrimSpace(r.Severity)
		if sev == "" {
			sev = "UNKNOWN"
		}

		callNames := collectMetavarCallNames(r.Root, "$FUN")
		for _, n := range callNames {
			plan.ExactCalls[strings.ToLower(n)] = append(plan.ExactCalls[strings.ToLower(n)], callRule{
				ID:       r.ID,
				Message:  msg,
				Severity: sev,
			})
		}

		callRes := collectMetavarRegex(r.Root, "$FUN")
		for _, reStr := range callRes {
			re, err := regexp.Compile(stripRegexQuotes(reStr))
			if err != nil {
				continue
			}
			plan.CallRegex = append(plan.CallRegex, callRegexRule{
				ID:       r.ID,
				Message:  msg,
				Severity: sev,
				Re:       re,
			})
		}

		patterns := collectPatternStrings(r.Root)
		for _, p := range patterns {
			fn, args, ok := parseCallPattern(p)
			if ok && fn != "" && !strings.HasPrefix(fn, "$") {
				plan.ExactCalls[strings.ToLower(fn)] = append(plan.ExactCalls[strings.ToLower(fn)], callRule{
					ID:       r.ID,
					Message:  msg,
					Severity: sev,
				})
			}

			if ok && fn != "" && strings.Contains(p, "$FMT") {
				argIdx := -1
				for i, a := range args {
					if strings.Contains(a, "$FMT") {
						argIdx = i
						break
					}
				}
				if argIdx >= 0 {
					fmtRegexes := collectMetavarRegex(r.Root, "$FMT")
					if len(fmtRegexes) > 0 {
						re, err := regexp.Compile(stripRegexQuotes(fmtRegexes[0]))
						if err == nil {
							plan.ArgRegex[strings.ToLower(fn)] = append(plan.ArgRegex[strings.ToLower(fn)], argRegexRule{
								ID:       r.ID,
								Message:  msg,
								Severity: sev,
								Func:     strings.ToLower(fn),
								ArgIndex: argIdx,
								Re:       re,
							})
						}
					}
				}
			}

			if isKeywordPattern(p) {
				plan.KeywordRules = append(plan.KeywordRules, keywordRule{
					ID:       r.ID,
					Message:  msg,
					Severity: sev,
					Needle:   p,
				})
			}
		}
	}
	plan.CallRegex = dedupCallRegex(plan.CallRegex)
	for k, v := range plan.ExactCalls {
		plan.ExactCalls[k] = dedupCallRules(v)
	}
	for k, v := range plan.ArgRegex {
		plan.ArgRegex[k] = dedupArgRegex(v)
	}
	plan.KeywordRules = dedupKeyword(plan.KeywordRules)
	if len(plan.KeywordRules) > 0 {
		plan.KeywordByFirstByte = make(map[byte][]keywordRule)
		for _, kr := range plan.KeywordRules {
			if kr.Needle == "" {
				continue
			}
			plan.KeywordByFirstByte[kr.Needle[0]] = append(plan.KeywordByFirstByte[kr.Needle[0]], kr)
		}
	}
	return plan, nil
}

func collectPatternStrings(node any) []string {
	var out []string
	switch v := node.(type) {
	case map[string]any:
		if p, ok := v["pattern"].(string); ok {
			p = strings.TrimSpace(p)
			if p != "" {
				out = append(out, p)
			}
		}
		if pe, ok := v["pattern-either"].([]any); ok {
			for _, it := range pe {
				out = append(out, collectPatternStrings(it)...)
			}
		}
		if ps, ok := v["patterns"].([]any); ok {
			for _, it := range ps {
				out = append(out, collectPatternStrings(it)...)
			}
		}
		for _, it := range v {
			out = append(out, collectPatternStrings(it)...)
		}
	case []any:
		for _, it := range v {
			out = append(out, collectPatternStrings(it)...)
		}
	}
	return out
}

func collectMetavarRegex(node any, metavariable string) []string {
	var out []string
	switch v := node.(type) {
	case map[string]any:
		if mv, ok := v["metavariable"].(string); ok && mv == metavariable {
			if re, ok := v["regex"].(string); ok {
				out = append(out, re)
			}
		}
		for _, it := range v {
			out = append(out, collectMetavarRegex(it, metavariable)...)
		}
	case []any:
		for _, it := range v {
			out = append(out, collectMetavarRegex(it, metavariable)...)
		}
	}
	return out
}

func collectMetavarCallNames(node any, metavariable string) []string {
	var out []string
	switch v := node.(type) {
	case map[string]any:
		if mv, ok := v["metavariable"].(string); ok && mv == metavariable {
			if peAny, ok := v["pattern-either"].([]any); ok {
				for _, it := range peAny {
					m, ok := it.(map[string]any)
					if !ok {
						continue
					}
					if p, ok := m["pattern"].(string); ok {
						p = strings.TrimSpace(p)
						if p != "" && !strings.ContainsAny(p, "()") {
							out = append(out, p)
						}
					}
				}
			}
		}
		for _, it := range v {
			out = append(out, collectMetavarCallNames(it, metavariable)...)
		}
	case []any:
		for _, it := range v {
			out = append(out, collectMetavarCallNames(it, metavariable)...)
		}
	}
	return out
}

func parseCallPattern(p string) (string, []string, bool) {
	p = strings.TrimSpace(p)
	if p == "" {
		return "", nil, false
	}
	open := strings.IndexByte(p, '(')
	if open <= 0 {
		return "", nil, false
	}
	close := -1
	depth := 0
	inStr := byte(0)
	esc := false
	for i := open; i < len(p); i++ {
		c := p[i]
		if inStr != 0 {
			if esc {
				esc = false
				continue
			}
			if c == '\\' {
				esc = true
				continue
			}
			if c == inStr {
				inStr = 0
			}
			continue
		}
		if c == '"' || c == '\'' {
			inStr = c
			continue
		}
		if c == '(' {
			depth++
			continue
		}
		if c == ')' {
			if depth == 0 {
				return "", nil, false
			}
			depth--
			if depth == 0 {
				close = i
				break
			}
		}
	}
	if close < open {
		return "", nil, false
	}
	tail := strings.TrimSpace(p[close+1:])
	if tail != "" && strings.Trim(tail, ";") != "" {
		return "", nil, false
	}
	fn := strings.TrimSpace(p[:open])
	argsRaw := strings.TrimSpace(p[open+1 : close])
	if argsRaw == "" {
		return fn, nil, true
	}
	args := splitArgs(argsRaw)
	for i := range args {
		args[i] = strings.TrimSpace(args[i])
	}
	return fn, args, true
}

func splitArgs(s string) []string {
	var out []string
	var buf strings.Builder
	inStr := false
	inChr := false
	esc := false
	depth := 0

	flush := func() {
		part := strings.TrimSpace(buf.String())
		out = append(out, part)
		buf.Reset()
	}

	for _, r := range s {
		if esc {
			buf.WriteRune(r)
			esc = false
			continue
		}
		if inStr {
			buf.WriteRune(r)
			if r == '\\' {
				esc = true
				continue
			}
			if r == '"' {
				inStr = false
			}
			continue
		}
		if inChr {
			buf.WriteRune(r)
			if r == '\\' {
				esc = true
				continue
			}
			if r == '\'' {
				inChr = false
			}
			continue
		}

		switch r {
		case '"':
			inStr = true
			buf.WriteRune(r)
		case '\'':
			inChr = true
			buf.WriteRune(r)
		case '(', '[', '{':
			depth++
			buf.WriteRune(r)
		case ')', ']', '}':
			if depth > 0 {
				depth--
			}
			buf.WriteRune(r)
		case ',':
			if depth == 0 {
				flush()
			} else {
				buf.WriteRune(r)
			}
		default:
			buf.WriteRune(r)
		}
	}
	if buf.Len() > 0 || strings.HasSuffix(s, ",") {
		flush()
	}
	return out
}

func stripRegexQuotes(s string) string {
	s = strings.TrimSpace(s)
	if len(s) >= 2 {
		if (s[0] == '"' && s[len(s)-1] == '"') || (s[0] == '\'' && s[len(s)-1] == '\'') {
			return s[1 : len(s)-1]
		}
	}
	return s
}

func isKeywordPattern(p string) bool {
	p = strings.TrimSpace(p)
	if p == "" {
		return false
	}
	if strings.ContainsAny(p, "()$") {
		return false
	}
	if strings.Contains(p, " ") {
		return false
	}
	if isIdentToken(p) {
		return false
	}
	return true
}

func isIdentToken(s string) bool {
	if s == "" {
		return false
	}
	c0 := s[0]
	if !((c0 >= 'a' && c0 <= 'z') || (c0 >= 'A' && c0 <= 'Z') || c0 == '_') {
		return false
	}
	for i := 1; i < len(s); i++ {
		c := s[i]
		if (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_' {
			continue
		}
		return false
	}
	return true
}

func collectFiles(target string) ([]string, error) {
	info, err := os.Stat(target)
	if err != nil {
		return nil, err
	}

	if !info.IsDir() {
		if ok := shouldScanFile(target); ok {
			return []string{target}, nil
		}
		return nil, errors.New("target is not a scanable text file")
	}

	var out []string
	err = filepath.WalkDir(target, func(path string, d fs.DirEntry, err error) error {
		if err != nil {
			return nil
		}
		if d.IsDir() {
			name := strings.ToLower(d.Name())
			if name == ".git" || name == "__pycache__" || name == "node_modules" {
				return filepath.SkipDir
			}
			return nil
		}
		if shouldScanFile(path) {
			out = append(out, path)
		}
		return nil
	})
	if err != nil {
		return nil, err
	}
	sort.Strings(out)
	return out, nil
}

func shouldScanFile(path string) bool {
	ext := strings.ToLower(filepath.Ext(path))
	switch ext {
	case ".c", ".h", ".cc", ".cpp", ".cxx", ".hpp", ".hh", ".hxx", ".i", ".ii", ".txt":
		return true
	default:
		return false
	}
}

func scanFiles(plan matchPlan, files []string, workers int) []finding {
	type job struct {
		path string
	}
	jobs := make(chan job, workers*2)
	results := make(chan []finding, workers*2)

	var wg sync.WaitGroup
	for i := 0; i < workers; i++ {
		wg.Add(1)
		go func() {
			defer wg.Done()
			for j := range jobs {
				results <- scanFile(plan, j.path)
			}
		}()
	}

	go func() {
		wg.Wait()
		close(results)
	}()

	go func() {
		for _, p := range files {
			jobs <- job{path: p}
		}
		close(jobs)
	}()

	var out []finding
	for batch := range results {
		out = append(out, batch...)
	}
	return out
}

func scanFile(plan matchPlan, path string) []finding {
	b, err := os.ReadFile(path)
	if err != nil {
		return nil
	}
	if bytes.IndexByte(b, 0) >= 0 {
		return nil
	}
	if len(b) > 20*1024*1024 {
		return nil
	}

	text := string(b)
	lines := strings.Split(text, "\n")

	abs, err := filepath.Abs(path)
	if err == nil {
		path = abs
	}

	seen := make(map[string]struct{})
	var out []finding

	add := func(lineNo int, ruleID, sev, msg, code, dangerousFunc string) {
		key := fmt.Sprintf("%s:%d:%s:%s:%s", path, lineNo, ruleID, dangerousFunc, code)
		if _, ok := seen[key]; ok {
			return
		}
		seen[key] = struct{}{}
		var f finding
		f.CheckID = ruleID
		f.Path = path
		f.Start.Line = lineNo
		f.Extra.Severity = sev
		f.Extra.Message = msg
		f.Extra.Lines = code
		f.Extra.DangerousFunc = dangerousFunc
		out = append(out, f)
	}

	for i, rawLine := range lines {
		lineNo := i + 1
		line := strings.TrimRight(rawLine, "\r")
		lineTrim := strings.TrimSpace(line)

		if len(plan.KeywordByFirstByte) > 0 {
			for b0, rules := range plan.KeywordByFirstByte {
				if strings.IndexByte(line, b0) < 0 {
					continue
				}
				for _, kr := range rules {
					if strings.Contains(line, kr.Needle) {
						add(lineNo, kr.ID, kr.Severity, kr.Message, lineTrim, "")
					}
				}
			}
		}

		if !strings.ContainsRune(line, '(') {
			continue
		}

		matches := callRe.FindAllStringSubmatchIndex(line, -1)
		for _, m := range matches {
			if len(m) < 4 {
				continue
			}
			fn := line[m[2]:m[3]]
			fnLower := strings.ToLower(fn)
			if isControlKeyword(fnLower) {
				continue
			}
			openPos := m[1] - 1
			if openPos < 0 || openPos >= len(line) || line[openPos] != '(' {
				continue
			}

			if rules := plan.ExactCalls[fnLower]; len(rules) > 0 {
				for _, r := range rules {
					if r.ID == "raptor-command-injection" && (fnLower == "system" || fnLower == "popen") {
						if arg0, ok := extractNthArgAt(line, openPos, 0); ok && isStringLiteralExpr(arg0) {
							continue
						}
					}
					add(lineNo, r.ID, r.Severity, r.Message, lineTrim, fn)
				}
			}

			if len(plan.CallRegex) > 0 {
				for _, rr := range plan.CallRegex {
					if rr.Re.MatchString(fn) {
						add(lineNo, rr.ID, rr.Severity, rr.Message, lineTrim, fn)
					}
				}
			}

			if argRules := plan.ArgRegex[fnLower]; len(argRules) > 0 {
				argCache := make(map[int]string)
				miss := make(map[int]struct{})
				for _, ar := range argRules {
					if ar.ArgIndex < 0 {
						continue
					}
					if _, ok := miss[ar.ArgIndex]; ok {
						continue
					}
					if _, ok := argCache[ar.ArgIndex]; !ok {
						if cand, ok := extractNthArgAt(line, openPos, ar.ArgIndex); ok {
							argCache[ar.ArgIndex] = strings.TrimSpace(cand)
						} else {
							miss[ar.ArgIndex] = struct{}{}
							continue
						}
					}
					cand := argCache[ar.ArgIndex]
					if ar.Re.MatchString(cand) {
						add(lineNo, ar.ID, ar.Severity, ar.Message, lineTrim, fn)
					}
				}
			}
		}
	}

	return out
}

func dedupCallRules(in []callRule) []callRule {
	seen := make(map[string]struct{})
	var out []callRule
	for _, r := range in {
		k := r.ID + "\n" + r.Severity + "\n" + r.Message
		if _, ok := seen[k]; ok {
			continue
		}
		seen[k] = struct{}{}
		out = append(out, r)
	}
	return out
}

func dedupCallRegex(in []callRegexRule) []callRegexRule {
	seen := make(map[string]struct{})
	var out []callRegexRule
	for _, r := range in {
		k := r.ID + "\n" + r.Severity + "\n" + r.Message + "\n" + r.Re.String()
		if _, ok := seen[k]; ok {
			continue
		}
		seen[k] = struct{}{}
		out = append(out, r)
	}
	return out
}

func dedupArgRegex(in []argRegexRule) []argRegexRule {
	seen := make(map[string]struct{})
	var out []argRegexRule
	for _, r := range in {
		k := r.ID + "\n" + r.Severity + "\n" + r.Message + "\n" + r.Func + "\n" + fmt.Sprintf("%d", r.ArgIndex) + "\n" + r.Re.String()
		if _, ok := seen[k]; ok {
			continue
		}
		seen[k] = struct{}{}
		out = append(out, r)
	}
	return out
}

func dedupKeyword(in []keywordRule) []keywordRule {
	seen := make(map[string]struct{})
	var out []keywordRule
	for _, r := range in {
		k := r.ID + "\n" + r.Severity + "\n" + r.Message + "\n" + r.Needle
		if _, ok := seen[k]; ok {
			continue
		}
		seen[k] = struct{}{}
		out = append(out, r)
	}
	return out
}

var (
	funcDefRe       = regexp.MustCompile(`^\s*(?:template\s*<[^>]*>\s*)?(?:[A-Za-z_~]\w*[\w:\<\>\,\s\*\&\(\)]*?\s+)?((?:~?[A-Za-z_]\w*|operator\s*[^\(\s]+)(?:::(?:~?[A-Za-z_]\w*|operator\s*[^\(\s]+))*)\s*\([^;]*\)\s*(?:const\s*)?(?:noexcept\s*)?\{\s*$`)
	controlKeywords = map[string]struct{}{
		"if":     {},
		"for":    {},
		"while":  {},
		"switch": {},
		"do":     {},
	}
)

func isControlKeyword(name string) bool {
	n := strings.TrimSpace(name)
	if idx := strings.LastIndex(n, "::"); idx >= 0 {
		n = strings.TrimSpace(n[idx+2:])
	}
	_, bad := controlKeywords[n]
	return bad
}

func displayUnitName(filePath string) string {
	base := filepath.Base(filePath)
	stem := strings.TrimSuffix(base, filepath.Ext(base))
	if i := strings.Index(stem, "@"); i >= 0 {
		stem = stem[:i]
	}
	if stem != "" {
		return stem
	}
	if base != "" {
		return base
	}
	return filePath
}

func loadFileLines(filePath string, cache map[string][]string) []string {
	if v, ok := cache[filePath]; ok {
		return v
	}
	b, err := os.ReadFile(filePath)
	if err != nil {
		cache[filePath] = nil
		return nil
	}
	s := string(b)
	s = strings.ReplaceAll(s, "\r\n", "\n")
	s = strings.ReplaceAll(s, "\r", "\n")
	lines := strings.Split(s, "\n")
	cache[filePath] = lines
	return lines
}

func inferFunctionName(filePath string, line int, fileCache map[string][]string) string {
	base := filepath.Base(filePath)
	stem := strings.TrimSuffix(base, filepath.Ext(base))
	if i := strings.Index(stem, "@"); i >= 0 {
		name := stem[:i]
		if name != "" {
			return name
		}
		return "<global>"
	}

	lines := loadFileLines(filePath, fileCache)
	if len(lines) == 0 {
		return "<global>"
	}

	idx := line - 1
	if idx < 0 {
		idx = 0
	}
	if idx >= len(lines) {
		idx = len(lines) - 1
	}
	start := idx - 300
	if start < 0 {
		start = 0
	}

	for i := idx; i >= start; i-- {
		s := strings.TrimSpace(lines[i])
		if s == "" {
			continue
		}
		if m := funcDefRe.FindStringSubmatch(lines[i]); len(m) > 1 {
			name := m[1]
			if !isControlKeyword(name) {
				return name
			}
		}
		if s == "{" && i > 0 {
			if m2 := funcDefRe.FindStringSubmatch(lines[i-1]); len(m2) > 1 {
				name := m2[1]
				if !isControlKeyword(name) {
					return name
				}
			}
		}
	}

	return "<global>"
}

func computeGroupScore(items []scoredItem) int {
	if len(items) == 0 {
		return 0
	}
	maxScore := items[0].Score
	uniqRules := make(map[string]struct{})
	severities := make(map[string]struct{})
	for _, it := range items {
		if it.Score > maxScore {
			maxScore = it.Score
		}
		uniqRules[it.RuleID] = struct{}{}
		severities[strings.ToUpper(strings.TrimSpace(it.Finding.Extra.Severity))] = struct{}{}
	}
	bonus := minInt(25, maxInt(0, (len(uniqRules)-1))*5)
	if _, ok := severities["ERROR"]; ok {
		bonus += 20
	}
	return maxScore + bonus
}

func computeFileScore(items []scoredItem, filePath string, fileCache map[string][]string) int {
	if len(items) == 0 {
		return 0
	}
	maxScore := items[0].Score
	uniqRules := make(map[string]struct{})
	severities := make(map[string]struct{})
	uniqFuncs := make(map[string]struct{})
	for _, it := range items {
		if it.Score > maxScore {
			maxScore = it.Score
		}
		uniqRules[it.RuleID] = struct{}{}
		severities[strings.ToUpper(strings.TrimSpace(it.Finding.Extra.Severity))] = struct{}{}
		uniqFuncs[inferFunctionName(filePath, it.Line, fileCache)] = struct{}{}
	}
	bonus := 0
	bonus += minInt(25, maxInt(0, (len(uniqRules)-1))*5)
	bonus += minInt(25, maxInt(0, (len(uniqFuncs)-1))*5)
	if _, ok := severities["ERROR"]; ok {
		bonus += 20
	}
	return maxScore + bonus
}

func computeDirScore(items []scoredItem, fileCache map[string][]string) int {
	if len(items) == 0 {
		return 0
	}
	byFile := make(map[string][]scoredItem)
	for _, it := range items {
		byFile[it.Path] = append(byFile[it.Path], it)
	}
	fileScores := make([]int, 0, len(byFile))
	for fp, fitems := range byFile {
		fileScores = append(fileScores, computeFileScore(fitems, fp, fileCache))
	}
	maxScore := 0
	for _, s := range fileScores {
		if s > maxScore {
			maxScore = s
		}
	}

	uniqRules := make(map[string]struct{})
	severities := make(map[string]struct{})
	for _, it := range items {
		uniqRules[it.RuleID] = struct{}{}
		severities[strings.ToUpper(strings.TrimSpace(it.Finding.Extra.Severity))] = struct{}{}
	}

	bonus := 0
	bonus += minInt(40, maxInt(0, (len(byFile)-1))*5)
	bonus += minInt(25, maxInt(0, (len(uniqRules)-1))*5)
	if _, ok := severities["ERROR"]; ok {
		bonus += 20
	}
	return maxScore + bonus
}

func countUniqueFiles(items []scoredItem) int {
	seen := make(map[string]struct{})
	for _, it := range items {
		seen[it.Path] = struct{}{}
	}
	return len(seen)
}

type lineEntry struct {
	Line    int
	RuleID  string
	Message string
	Item    scoredItem
}

type funcEntry struct {
	Score int
	Name  string
	Items []scoredItem
}

type fileEntry struct {
	Score int
	Path  string
	Items []scoredItem
}

type dirEntry struct {
	Score int
	Path  string
	Items []scoredItem
}

func sortItemsByScoreLineRule(items []scoredItem) {
	sort.Slice(items, func(i, j int) bool {
		if items[i].Score != items[j].Score {
			return items[i].Score > items[j].Score
		}
		if items[i].Line != items[j].Line {
			return items[i].Line < items[j].Line
		}
		return items[i].RuleID < items[j].RuleID
	})
}

func sortItemsByScorePathLineRule(items []scoredItem) {
	sort.Slice(items, func(i, j int) bool {
		if items[i].Score != items[j].Score {
			return items[i].Score > items[j].Score
		}
		if items[i].Path != items[j].Path {
			return items[i].Path < items[j].Path
		}
		if items[i].Line != items[j].Line {
			return items[i].Line < items[j].Line
		}
		return items[i].RuleID < items[j].RuleID
	})
}

func buildLineEntries(items []scoredItem) []lineEntry {
	byLine := make(map[string]scoredItem)
	for _, it := range items {
		key := fmt.Sprintf("%d\x00%s\x00%s", it.Line, it.RuleID, it.Message)
		if prev, ok := byLine[key]; !ok || it.Score > prev.Score {
			byLine[key] = it
		}
	}
	out := make([]lineEntry, 0, len(byLine))
	for _, v := range byLine {
		out = append(out, lineEntry{
			Line:    v.Line,
			RuleID:  v.RuleID,
			Message: v.Message,
			Item:    v,
		})
	}
	sort.Slice(out, func(i, j int) bool {
		if out[i].Item.Score != out[j].Item.Score {
			return out[i].Item.Score > out[j].Item.Score
		}
		if out[i].Line != out[j].Line {
			return out[i].Line < out[j].Line
		}
		return out[i].RuleID < out[j].RuleID
	})
	return out
}

func printLineEntry(prefix string, le lineEntry) {
	fmt.Printf("%s- Line %d: %s (score=%d)\n", prefix, le.Line, le.RuleID, le.Item.Score)
	msgPrefix := prefix + "  "
	for _, ml := range strings.Split(le.Message, "\n") {
		ml = strings.TrimRight(ml, "\r")
		if ml == "" {
			continue
		}
		fmt.Printf("%s%s\n", msgPrefix, ml)
	}
	code := strings.TrimSpace(le.Item.Finding.Extra.Lines)
	if code != "" {
		fmt.Printf("%sCode: %s\n", msgPrefix, code)
	}
}

func buildFuncEntries(filePath string, items []scoredItem, fileCache map[string][]string) []funcEntry {
	funcGroups := make(map[string][]scoredItem)
	for _, it := range items {
		fn := inferFunctionName(filePath, it.Line, fileCache)
		funcGroups[fn] = append(funcGroups[fn], it)
	}
	out := make([]funcEntry, 0, len(funcGroups))
	for fn, fitems := range funcGroups {
		sortItemsByScoreLineRule(fitems)
		out = append(out, funcEntry{
			Score: computeGroupScore(fitems),
			Name:  fn,
			Items: fitems,
		})
	}
	sort.Slice(out, func(i, j int) bool {
		if out[i].Score != out[j].Score {
			return out[i].Score > out[j].Score
		}
		return out[i].Name < out[j].Name
	})
	return out
}

func buildFileEntries(byFile map[string][]scoredItem, fileCache map[string][]string) []fileEntry {
	out := make([]fileEntry, 0, len(byFile))
	for fp, fitems := range byFile {
		sortItemsByScoreLineRule(fitems)
		out = append(out, fileEntry{
			Score: computeFileScore(fitems, fp, fileCache),
			Path:  fp,
			Items: fitems,
		})
	}
	sort.Slice(out, func(i, j int) bool {
		if out[i].Score != out[j].Score {
			return out[i].Score > out[j].Score
		}
		return out[i].Path < out[j].Path
	})
	return out
}

func printByLine(items []scoredItem) {
	sort.Slice(items, func(i, j int) bool {
		if items[i].Score != items[j].Score {
			return items[i].Score > items[j].Score
		}
		if items[i].Path != items[j].Path {
			return items[i].Path < items[j].Path
		}
		if items[i].Line != items[j].Line {
			return items[i].Line < items[j].Line
		}
		return items[i].RuleID < items[j].RuleID
	})

	for _, it := range items {
		fmt.Printf("\nLocation: %s:%d (score=%d)\n", it.Path, it.Line, it.Score)
		fmt.Printf("  - Rule: %s\n", it.RuleID)
		for _, ml := range strings.Split(it.Message, "\n") {
			ml = strings.TrimRight(ml, "\r")
			if ml == "" {
				continue
			}
			fmt.Printf("    %s\n", ml)
		}
		code := strings.TrimSpace(it.Finding.Extra.Lines)
		if code != "" {
			fmt.Printf("    Code: %s\n", code)
		}
	}
	fmt.Printf("\n[*] Total unique findings (after filters): %d (files=%d)\n", len(items), countUniqueFiles(items))
}

func printByAPI(items []scoredItem) {
	fileCache := make(map[string][]string)
	byFile := make(map[string]map[string]map[string]struct{})

	for _, it := range items {
		api := strings.TrimSpace(it.Finding.Extra.DangerousFunc)
		if api == "" {
			continue
		}
		fn := inferFunctionName(it.Path, it.Line, fileCache)
		if _, ok := byFile[it.Path]; !ok {
			byFile[it.Path] = make(map[string]map[string]struct{})
		}
		if _, ok := byFile[it.Path][fn]; !ok {
			byFile[it.Path][fn] = make(map[string]struct{})
		}
		byFile[it.Path][fn][api] = struct{}{}
	}

	files := make([]string, 0, len(byFile))
	for fp := range byFile {
		files = append(files, fp)
	}
	sort.Strings(files)

	fmt.Println("File\tFunction\tDangerousFunctions")
	totalFuncs := 0
	for _, fp := range files {
		funcs := make([]string, 0, len(byFile[fp]))
		for fn := range byFile[fp] {
			funcs = append(funcs, fn)
		}
		sort.Strings(funcs)

		for _, fn := range funcs {
			apis := make([]string, 0, len(byFile[fp][fn]))
			for api := range byFile[fp][fn] {
				apis = append(apis, api)
			}
			sort.Strings(apis)
			fmt.Printf("%s\t%s\t%s\n", fp, fn, strings.Join(apis, ","))
			totalFuncs++
		}
	}

	fmt.Printf("\n[*] Total files: %d (functions=%d)\n", len(files), totalFuncs)
}

func printByFile(items []scoredItem) {
	byFile := make(map[string][]scoredItem)
	for _, it := range items {
		byFile[it.Path] = append(byFile[it.Path], it)
	}
	fileCache := make(map[string][]string)
	entries := buildFileEntries(byFile, fileCache)

	for _, fe := range entries {
		unit := displayUnitName(fe.Path)
		funcs := buildFuncEntries(fe.Path, fe.Items, fileCache)

		fmt.Printf("\nLocation: %s (unit=%s, score=%d, functions=%d)\n", fe.Path, unit, fe.Score, len(funcs))
		for _, fn := range funcs {
			fmt.Printf("  Function: %s (score=%d, hits=%d)\n", fn.Name, fn.Score, len(fn.Items))
			lines := buildLineEntries(fn.Items)
			for _, le := range lines {
				printLineEntry("    ", le)
			}
		}
	}

	fmt.Printf("\n[*] Total files (after filters): %d\n", len(entries))
}

func printByFunction(items []scoredItem) {
	byFile := make(map[string][]scoredItem)
	for _, it := range items {
		byFile[it.Path] = append(byFile[it.Path], it)
	}
	fileCache := make(map[string][]string)
	entries := buildFileEntries(byFile, fileCache)

	for _, fe := range entries {
		funcs := buildFuncEntries(fe.Path, fe.Items, fileCache)

		fmt.Printf("\nLocation: %s (score=%d, functions=%d)\n", fe.Path, fe.Score, len(funcs))
		for _, fn := range funcs {
			fmt.Printf("  Function: %s (score=%d, hits=%d)\n", fn.Name, fn.Score, len(fn.Items))
			lines := buildLineEntries(fn.Items)
			for _, le := range lines {
				printLineEntry("    ", le)
			}
		}
	}

	fmt.Printf("\n[*] Total files (after filters): %d\n", len(entries))
}

func printByDir(items []scoredItem) {
	byDir := make(map[string][]scoredItem)
	for _, it := range items {
		byDir[filepath.Dir(it.Path)] = append(byDir[filepath.Dir(it.Path)], it)
	}
	fileCache := make(map[string][]string)

	var dirs []dirEntry
	for dp, ditems := range byDir {
		sortItemsByScorePathLineRule(ditems)
		dirs = append(dirs, dirEntry{
			Score: computeDirScore(ditems, fileCache),
			Path:  dp,
			Items: ditems,
		})
	}
	sort.Slice(dirs, func(i, j int) bool {
		if dirs[i].Score != dirs[j].Score {
			return dirs[i].Score > dirs[j].Score
		}
		return dirs[i].Path < dirs[j].Path
	})

	for _, de := range dirs {
		byFile := make(map[string][]scoredItem)
		for _, it := range de.Items {
			byFile[it.Path] = append(byFile[it.Path], it)
		}
		fmt.Printf("\nLocation: %s (score=%d, units=%d)\n", de.Path, de.Score, len(byFile))
		files := buildFileEntries(byFile, fileCache)

		for _, fe := range files {
			unit := displayUnitName(fe.Path)
			funcs := buildFuncEntries(fe.Path, fe.Items, fileCache)

			fmt.Printf("  Unit: %s (file=%s, score=%d, functions=%d)\n", unit, fe.Path, fe.Score, len(funcs))
			for _, fn := range funcs {
				fmt.Printf("    Function: %s (score=%d, hits=%d)\n", fn.Name, fn.Score, len(fn.Items))
				lines := buildLineEntries(fn.Items)
				for _, le := range lines {
					printLineEntry("      ", le)
				}
			}
		}
	}

	fmt.Printf("\n[*] Total directories (after filters): %d (files=%d)\n", len(dirs), countUniqueFiles(items))
}

func minInt(a, b int) int {
	if a < b {
		return a
	}
	return b
}

func maxInt(a, b int) int {
	if a > b {
		return a
	}
	return b
}

func max(a, b int) int {
	if a > b {
		return a
	}
	return b
}

func fatal(msg string) {
	_, _ = fmt.Fprintln(os.Stderr, msg)
	os.Exit(2)
}
