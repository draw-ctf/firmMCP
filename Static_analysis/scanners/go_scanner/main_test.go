package main

import (
	"os"
	"path/filepath"
	"testing"
)

func TestScannerFindsBasicAPIs(t *testing.T) {
	rulesDir := filepath.Join("..", "rule")
	if st, err := os.Stat(rulesDir); err != nil || !st.IsDir() {
		t.Fatalf("rules dir not found: %s", rulesDir)
	}

	rules, err := loadRules(rulesDir)
	if err != nil {
		t.Fatalf("loadRules: %v", err)
	}
	plan, err := buildPlan(rules)
	if err != nil {
		t.Fatalf("buildPlan: %v", err)
	}

	tmpDir := t.TempDir()
	src := `
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char **argv) {
  char buf[128];
  scanf("%s", buf);
  system(argv[1]);
  strcpy(buf, argv[1]);
  return 0;
}
`
	fp := filepath.Join(tmpDir, "main.c")
	if err := os.WriteFile(fp, []byte(src), 0644); err != nil {
		t.Fatalf("write temp c: %v", err)
	}

	findings := scanFile(plan, fp)
	if len(findings) == 0 {
		t.Fatalf("expected findings, got 0")
	}

	ids := make(map[string]struct{})
	for _, f := range findings {
		ids[f.CheckID] = struct{}{}
	}

	if _, ok := ids["raptor-command-injection"]; !ok {
		t.Fatalf("expected raptor-command-injection, got ids=%v", ids)
	}
	if _, ok := ids["raptor-insecure-api-strcpy-stpcpy-strcat"]; !ok {
		t.Fatalf("expected raptor-insecure-api-strcpy-stpcpy-strcat, got ids=%v", ids)
	}
	if _, ok := ids["raptor-insecure-api-scanf-etc"]; !ok {
		t.Fatalf("expected raptor-insecure-api-scanf-etc, got ids=%v", ids)
	}
}

func TestHardcodedSystemDoesNotTriggerCommandInjection(t *testing.T) {
	rulesDir := filepath.Join("..", "rule")
	if st, err := os.Stat(rulesDir); err != nil || !st.IsDir() {
		t.Fatalf("rules dir not found: %s", rulesDir)
	}

	rules, err := loadRules(rulesDir)
	if err != nil {
		t.Fatalf("loadRules: %v", err)
	}
	plan, err := buildPlan(rules)
	if err != nil {
		t.Fatalf("buildPlan: %v", err)
	}

	tmpDir := t.TempDir()
	src := `
#include <stdlib.h>
int main() {
  system("rm -f /tmp/webdata.gz");
  system ("rm -f /tmp/webdata2.gz");
  popen("ls -la", "r");
  return 0;
}
`
	fp := filepath.Join(tmpDir, "main.c")
	if err := os.WriteFile(fp, []byte(src), 0644); err != nil {
		t.Fatalf("write temp c: %v", err)
	}

	findings := scanFile(plan, fp)
	for _, f := range findings {
		if f.CheckID == "raptor-command-injection" {
			t.Fatalf("unexpected raptor-command-injection on hardcoded system/popen: %v", f.Extra.Lines)
		}
	}
}

func TestComputeScoreLowersBoundedAPIs(t *testing.T) {
	mk := func(sev, id, msg, line string) finding {
		var f finding
		f.CheckID = id
		f.Extra.Severity = sev
		f.Extra.Message = msg
		f.Extra.Lines = line
		return f
	}

	sprintfFinding := mk("ERROR", "raptor-format-string-bugs", "format-string", `sprintf(buf, argv[1]);`)
	snprintfFinding := mk("ERROR", "raptor-format-string-bugs", "format-string", `snprintf(buf, sizeof(buf), "%s", argv[1]);`)
	if computeScore(snprintfFinding) >= computeScore(sprintfFinding) {
		t.Fatalf("expected snprintf score < sprintf score; snprintf=%d sprintf=%d", computeScore(snprintfFinding), computeScore(sprintfFinding))
	}

	strcpyFinding := mk("WARNING", "raptor-write-into-stack-buffer", "overflow", `strcpy(dst, src);`)
	memcpyFinding := mk("WARNING", "raptor-write-into-stack-buffer", "overflow", `memcpy(dst, src, n);`)
	if computeScore(memcpyFinding) >= computeScore(strcpyFinding) {
		t.Fatalf("expected memcpy score < strcpy score; memcpy=%d strcpy=%d", computeScore(memcpyFinding), computeScore(strcpyFinding))
	}

	snprintfWeakBound := mk("ERROR", "raptor-format-string-bugs", "format-string", `snprintf(buf, n, "%s", argv[1]);`)
	if computeScore(snprintfFinding) >= computeScore(snprintfWeakBound) {
		t.Fatalf("expected snprintf(sizeof) score < snprintf(n) score; sizeof=%d n=%d", computeScore(snprintfFinding), computeScore(snprintfWeakBound))
	}

	memcpySized := mk("WARNING", "raptor-write-into-stack-buffer", "overflow", `memcpy(dst, src, sizeof(dst));`)
	if computeScore(memcpySized) >= computeScore(memcpyFinding) {
		t.Fatalf("expected memcpy(sizeof) score < memcpy(n) score; sizeof=%d n=%d", computeScore(memcpySized), computeScore(memcpyFinding))
	}
}

func TestComputeScoreDowngradesFormatWithoutStringSpecifier(t *testing.T) {
	mk := func(sev, id, msg, line string) finding {
		var f finding
		f.CheckID = id
		f.Extra.Severity = sev
		f.Extra.Message = msg
		f.Extra.Lines = line
		return f
	}

	base := mk("ERROR", "raptor-format-string-bugs", "format-string", `sprintf(buf, "%s_%d", argv[1], 42);`)
	nonString := mk("ERROR", "raptor-format-string-bugs", "format-string", `sprintf(buf, "newap_text_%d", param_3);`)
	if computeScore(nonString) >= computeScore(base) {
		t.Fatalf("expected non-string format score < base; nonString=%d base=%d", computeScore(nonString), computeScore(base))
	}
}

func TestComputeScorePrioritizesCommandInjectionOverOverflow(t *testing.T) {
	mk := func(sev, id, msg, line string) finding {
		var f finding
		f.CheckID = id
		f.Extra.Severity = sev
		f.Extra.Message = msg
		f.Extra.Lines = line
		return f
	}

	cmd := mk("WARNING", "raptor-command-injection", "command-injection", `system(cmd);`)
	ovf := mk("ERROR", "raptor-write-into-stack-buffer", "overflow", `strcpy(dst, src);`)
	if computeScore(cmd) <= computeScore(ovf) {
		t.Fatalf("expected command-injection score > overflow; cmd=%d ovf=%d", computeScore(cmd), computeScore(ovf))
	}
}

func TestKeywordDoesNotTriggerOnMallocSubstring(t *testing.T) {
	rulesDir := filepath.Join("..", "rule")
	if st, err := os.Stat(rulesDir); err != nil || !st.IsDir() {
		t.Fatalf("rules dir not found: %s", rulesDir)
	}

	rules, err := loadRules(rulesDir)
	if err != nil {
		t.Fatalf("loadRules: %v", err)
	}
	plan, err := buildPlan(rules)
	if err != nil {
		t.Fatalf("buildPlan: %v", err)
	}

	tmpDir := t.TempDir()
	src := `
void f() {
  mem_malloc(5000);
}
`
	fp := filepath.Join(tmpDir, "x.c")
	if err := os.WriteFile(fp, []byte(src), 0644); err != nil {
		t.Fatalf("write temp c: %v", err)
	}

	findings := scanFile(plan, fp)
	for _, f := range findings {
		if f.CheckID == "raptor-integer-wraparound" {
			t.Fatalf("unexpected raptor-integer-wraparound on mem_malloc substring: %v", f.Extra.Lines)
		}
	}
}

func TestOffByOneDoesNotTriggerOnPlainStrlen(t *testing.T) {
	rulesDir := filepath.Join("..", "rule")
	if st, err := os.Stat(rulesDir); err != nil || !st.IsDir() {
		t.Fatalf("rules dir not found: %s", rulesDir)
	}

	rules, err := loadRules(rulesDir)
	if err != nil {
		t.Fatalf("loadRules: %v", err)
	}
	plan, err := buildPlan(rules)
	if err != nil {
		t.Fatalf("buildPlan: %v", err)
	}

	tmpDir := t.TempDir()
	src := `
#include <string.h>
void f(const char *s) {
  size_t n = strlen(s);
  (void)n;
}
`
	fp := filepath.Join(tmpDir, "y.c")
	if err := os.WriteFile(fp, []byte(src), 0644); err != nil {
		t.Fatalf("write temp c: %v", err)
	}

	findings := scanFile(plan, fp)
	for _, f := range findings {
		if f.CheckID == "raptor-off-by-one" {
			t.Fatalf("unexpected raptor-off-by-one on plain strlen: %v", f.Extra.Lines)
		}
	}
}
