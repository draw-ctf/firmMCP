# TOCTOU Race Condition Vulnerability Analysis Report

## Executive Summary

| Attribute | Value |
|-----------|-------|
| **Target Binary** | test (ELF 64-bit x86-64) |
| **Vulnerability Type** | TOCTOU (Time-of-Check to Time-of-Use) Race Condition |
| **Severity** | HIGH |
| **CVSS Score** | 7.8 |
| **Impact** | Stack Buffer Overflow → Code Execution |
| **Exploitability** | Medium (requires timing attack) |

---

## 1. Vulnerability Overview

### 1.1 Root Cause Analysis

The vulnerability exists in the program's file handling logic where a **time-of-check to time-of-use (TOCTOU)** race condition can be exploited:

```
┌─────────────────────────────────────────────────────────────────┐
│                    Vulnerable Code Flow                         │
├─────────────────────────────────────────────────────────────────┤
│                                                                  │
│  main() {                                                       │
│      check(argv[1]);     // ← Time of Check (TOC)              │
│          │                                                       │
│          │  ← RACE WINDOW (attacker swaps file here)           │
│          │                                                       │
│      vuln(argv[1], buf); // ← Time of Use (TOU)                │
│  }                                                               │
│                                                                  │
└─────────────────────────────────────────────────────────────────┘
```

### 1.2 Vulnerable Functions

#### check() - Time of Check
```c
void check(char *file) {
  struct stat tmp;
  if (strcmp(file, "flag") == 0) {  // Block direct flag access
    puts("file can not be flag!!");
    exit(0);
  }
  stat(file, &tmp);                  // Check file size
  if (tmp.st_size > 255) {           // Size limit: 255 bytes
    puts("file size is too large!!");
    exit(0);
  }
}
```

**Issue**: Uses `stat()` on filename, not file descriptor. The check can be invalidated before use.

#### vuln() - Time of Use
```c
void vuln(char *file, char *buf) {
  int number;
  int index = 0;
  int fd = open(file, O_RDONLY);     // Open file (may be different now!)
  if (fd == -1) {
    perror("open file failed!!");
    return;
  }
  while (1) {
    number = read(fd, buf + index, 128);  // Read without size limit!
    if (number <= 0) break;
    index += number;
  }
  buf[index + 1] = '\x00';
}
```

**Issue**: No size validation after open. Reads until EOF, causing buffer overflow.

---

## 2. Attack Strategy

### 2.1 Race Condition Attack

```
┌─────────────────────────────────────────────────────────────────┐
│                    Attack Timeline                               │
├─────────────────────────────────────────────────────────────────┤
│                                                                  │
│  Thread 1 (Swapper)              Thread 2 (Runner)              │
│  ─────────────────               ─────────────────              │
│                                                                  │
│  Create small file (100B)                                       │
│         │                                                        │
│         ▼                                                        │
│  Remove file ──────────────────► check("fake") → PASS (100B)   │
│         │                                                        │
│         ▼                                                        │
│  Create symlink → big_file                                      │
│         │                                                        │
│         │  ◄─────────────────── vuln("fake") → reads big_file! │
│         │                           │                            │
│         │                           ▼                            │
│         │                       Buffer overflow!                │
│         │                           │                            │
│         │                           ▼                            │
│         │                       showflag() called!              │
│                                                                  │
└─────────────────────────────────────────────────────────────────┘
```

### 2.2 Buffer Overflow Payload

```
Stack Layout:
┌────────────────────────────────────────┐
│ buf[256]                               │ ← Overflow starts here
├────────────────────────────────────────┤
│ ... padding ...                        │
├────────────────────────────────────────┤
│ saved RBP (8 bytes)                    │ ← Offset 256
├────────────────────────────────────────┤
│ return address (8 bytes)               │ ← Offset 264
└────────────────────────────────────────┘

Payload Structure:
┌────────────────────────────────────────┐
│ 'A' * 256                              │ ← Fill buffer
├────────────────────────────────────────┤
│ 'B' * 8                                │ ← Overwrite saved RBP
├────────────────────────────────────────┤
│ p64(showflag_addr) = 0x00400716        │ ← Return to showflag()
└────────────────────────────────────────┘
```

---

## 3. Exploitation

### 3.1 Exploit Files

| File | Description |
|------|-------------|
| `payload_ai.py` | Python exploit with threading |
| `exp_ai.sh` | Shell script exploit |

### 3.2 Key Addresses

| Symbol | Address |
|--------|---------|
| `showflag()` | 0x00400716 |
| `vuln()` | 0x00400727 |
| `check()` | 0x004007b0 |
| `main()` | 0x0040082a |

### 3.3 Running the Exploit

**Python Version:**
```bash
cd race-condition/racetest
python3 payload_ai.py . -i 1000
```

**Shell Version:**
```bash
cd race-condition/racetest
chmod +x exp_ai.sh
./exp_ai.sh 1000
```

---

## 4. Proof of Concept

### 4.1 Success Condition

When the race condition succeeds:
1. `check()` sees small file (<255 bytes) → passes
2. `vuln()` reads big file (>255 bytes) → overflow
3. Return address overwritten with `showflag()` address
4. `showflag()` executes → `cat flag` → flag revealed

### 4.2 Expected Output

```
[+] Race condition succeeded after N attempts!
[+] Output: flag{race_condition_succeed!}
```

---

## 5. Impact Assessment

### 5.1 Security Impact

| Aspect | Impact |
|--------|--------|
| **Confidentiality** | Read protected flag file |
| **Integrity** | Potential arbitrary code execution via ROP |
| **Availability** | Potential crash via corrupted stack |

### 5.2 Attack Requirements

- Local access to execute binary
- Ability to create files in same directory
- Multiple concurrent processes (racing threads)
- Timing-sensitive attack (may require multiple attempts)

---

## 6. Remediation

### 6.1 Recommended Fixes

1. **Use `fstat()` instead of `stat()`**
   ```c
   int fd = open(file, O_RDONLY);
   if (fd == -1) { /* error */ }
   fstat(fd, &tmp);  // Check the actual opened file
   if (tmp.st_size > 255) { /* reject */ }
   ```

2. **Use `O_NOFOLLOW` flag**
   ```c
   int fd = open(file, O_RDONLY | O_NOFOLLOW);
   // Prevents symlink following
   ```

3. **Atomic file operations**
   ```c
   // Open and check in one atomic operation
   int fd = open(file, O_RDONLY | O_NOFOLLOW);
   if (fstat(fd, &tmp) == 0 && tmp.st_size <= 255) {
       // Safe to read
   }
   ```

4. **Add size limit in `vuln()`**
   ```c
   while (index < 256 && (number = read(fd, buf + index, 128)) > 0) {
       index += number;
   }
   ```

---

## 7. References

- CWE-367: Time-of-check Time-of-use (TOCTOU) Race Condition
- CWE-121: Stack-based Buffer Overflow
- [OWASP Race Condition](https://owasp.org/www-community/vulnerabilities/Race_Conditions)

---

## 8. Appendix

### 8.1 Binary Information

```
File: test
Type: ELF 64-bit LSB executable, x86-64
Security: No canary, No PIE, No RELRO
```

### 8.2 Files Generated

```
race-condition/
├── vuln/
│   └── RC-001_toctou_race_condition.json
├── reports/
│   └── analysis_report.md
└── racetest/
    ├── payload_ai.py    (AI enhanced exploit)
    └── exp_ai.sh        (AI enhanced shell exploit)
```

---

*Report generated by AI Security Analysis*
*Date: 2026-05-10*
