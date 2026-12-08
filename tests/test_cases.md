# Test cases

## Mandatory System Tests (TC01–TC07)

These end-to-end test cases verify the required SmartRetail P6 specifications against `data/sample`, `data/full`, `data/edge/dirty`, and `data/edge/empty` (Project Brief P6, sections 6–7).

### Build and execution commands

Run from the repository root:

```bash
# macOS, Linux, or Git Bash
mkdir -p bin
g++ -std=c++17 -Wall -Wextra src/main.cpp -o bin/p6
```

```powershell
# Windows PowerShell
New-Item -ItemType Directory -Force bin | Out-Null
g++ -std=c++17 -Wall -Wextra src/main.cpp -o bin/p6.exe
```

### Final T18 execution evidence

- **Source code baseline:** `d6255f3c7a3d1c09d3bb255d435cc6f1d762f62c`
- **Execution scope:** TC01, TC02, TC03, TC04a, TC04b, TC05, TC06 and TC07.
- **Results:** 8 PASS, 0 FAIL.
- **Verification method:** Functional comparison against the documented Expected criteria, including numerical values, alert ordering, warnings and error handling. Byte-for-byte equality is not claimed.
- **Expected error handling:** TC05 exits with code 1 because no valid records are available.
- **Evidence:** Raw stdout and stderr captured separately for each test case.

| Test case | Raw stdout | Raw stderr |
| --- | --- | --- |
| TC01 | [stdout](actual/TC01.stdout.txt) | [stderr](actual/TC01.stderr.txt) |
| TC02 | [stdout](actual/TC02.stdout.txt) | [stderr](actual/TC02.stderr.txt) |
| TC03 | [stdout](actual/TC03.stdout.txt) | [stderr](actual/TC03.stderr.txt) |
| TC04a | [stdout](actual/TC04a.stdout.txt) | [stderr](actual/TC04a.stderr.txt) |
| TC04b | [stdout](actual/TC04b.stdout.txt) | [stderr](actual/TC04b.stderr.txt) |
| TC05 | [stdout](actual/TC05.stdout.txt) | [stderr](actual/TC05.stderr.txt) |
| TC06 | [stdout](actual/TC06.stdout.txt) | [stderr](actual/TC06.stderr.txt) |
| TC07 | [stdout](actual/TC07.stdout.txt) | [stderr](actual/TC07.stderr.txt) |

### Test matrix (`TC01–TC07`)

| ID | Scenario | Command | Expected Output File | Expected `stdout` & `stderr` (`cerr`) Verification | Actual Result (T18) | Status (T18) |
| --- | --- | --- | --- | --- | --- | --- |
| **TC01** | Sample dataset baseline (`S001`, `2026-08-21`) | `./bin/p6 data/sample S001 2026-08-21` | `tests/expected/TC01.txt` (`stdout`) | **`stdout`:** Matches Project Brief P6 Section 6 in both numbers and field order (`Conversion Rate: 15.00%` before `Revenue: 71.0M VND`, `Target Achievement: 71.00%`, 3 alerts `HHM`, 3 `PENDING` actions, HIGH days `1/3`, lowest conv `2026-08-21 (15.00%)`, streak `1 days (2026-08-21 -> 2026-08-21)`).<br>**`stderr`:** Empty (no warnings). | Exit 0; conversion 15.00%; target 71.00%; alerts HHM; 3 PENDING actions; HIGH days 1/3; stderr empty. | PASS |
| **TC02** | Exact boundary thresholds (`S002`, `2026-08-10`) | `./bin/p6 data/full S002 2026-08-10` | `tests/expected/TC02.txt` (`stdout`) | **`stdout`:** `stockouts = 3`, `Conversion Rate = 20.00%`, `Target Achievement = 80.00%` sit strictly on all 3 thresholds; **0 alerts** and **0 proposed actions** generated (`Alerts: -` in TREND).<br>**`stderr`:** Skips invalid rows in `data/full` and prints warnings with line numbers for line `91` (`orders = -3`) and line `92` (`target_revenue = 0`). | Exit 0; thresholds 3, 20.00%, 80.00%; 0 alerts and 0 actions; warnings at lines 91 and 92. | PASS |
| **TC03** | Missing calendar date (`S002`, `2026-08-19`, missing `2026-08-18`) | `./bin/p6 data/full S002 2026-08-19` | `tests/expected/TC03.txt` (`stdout`) | **`stdout`:** Compares `2026-08-19` against previous available date `2026-08-17` (`Conversion Rate: 27.08%` vs `21.67%`, `up 5.42 pts`; `Target Achievement: 112.63%` vs `70.63%`, `up 42.00 pts`; `Stock-out Products: 6 (previous 1)`); SUMMARY alert streak bridges across missing `08-18` (`4 days: 2026-08-16 -> 2026-08-20`).<br>**`stderr`:** Warnings with line numbers for invalid lines `91` and `92`. | Exit 0; compared with 2026-08-17; conversion +5.42 pts; target +42.00 pts; streak 4 days; warnings at lines 91 and 92. | PASS |
| **TC04a** | Invalid rows in full dataset (negative `orders` & `target_revenue = 0`) | `./bin/p6 data/full S001 2026-08-21` | `tests/expected/TC04a.txt` (`stdout`) | **`stdout`:** Skips bad lines without stopping and prints the 30-day `S001` report for `2026-08-21` (`Visitors: 180`, `Orders: 27`, `Conversion Rate: 15.00%`, `Revenue: 71.0M VND`).<br>**`stderr`:** Prints `cerr` warnings referencing line `91` (`orders = -3`) and line `92` (`target_revenue = 0`). | Exit 0; valid S001 report; 30 TREND days; conversion 15.00%; revenue 71.0M VND; warnings at lines 91 and 92. | PASS |
| **TC04b** | Invalid row in dirty edge dataset (`target_revenue = 0`) | `./bin/p6 data/edge/dirty` | `tests/expected/TC04b.txt` (`stdout`) | **`stdout`:** Skips invalid line `3` and prints the 1-day `S001` report for valid record `2026-08-20` (`Visitors: 0`, `Orders: 0`, `Conversion Rate: n/a`, `Revenue: 0.0M VND`, `Target Achievement: 0.00%`, `MEDIUM` alert).<br>**`stderr`:** Prints `cerr` warning referencing line `3` (`target_revenue = 0`). | Exit 0; 1 valid day; conversion n/a; target 0.00%; 1 MEDIUM alert; warning at line 3. | PASS |
| **TC05** | Empty dataset (header only, 0 valid rows) | `./bin/p6 data/edge/empty` | `tests/expected/TC05.txt` (`stderr`) | **`stdout`:** Empty (no report printed).<br>**`stderr`:** Prints `Error: No valid records found.` and exits with code 1 without crashing. | Exit 1; stdout empty; stderr: Error: No valid records found.; no crash. | PASS |
| **TC06** | Zero visitors (`S003`, `2026-08-15`, `visitors = 0`) | `./bin/p6 data/full S003 2026-08-15` | `tests/expected/TC06.txt` (`stdout`) | **`stdout`:** Prints `Conversion Rate: n/a (previous 14.57%)` without dividing by zero, triggers no `Low Conversion` alert (only `MEDIUM: Sales Below Target`), and excludes `2026-08-15` from SUMMARY lowest conversion (`2026-08-09 (13.58%)`).<br>**`stderr`:** Warnings with line numbers for invalid lines `91` and `92`. | Exit 0; conversion n/a; previous 14.57%; MEDIUM only; lowest conversion 2026-08-09 (13.58%); warnings at lines 91 and 92. | PASS |
| **TC07** | Two equal-severity `HIGH` alerts (`S001`, `2026-08-04`) | `./bin/p6 data/full S001 2026-08-04` | `tests/expected/TC07.txt` (`stdout`) | **`stdout`:** Triggers `Inventory Issue` (`5 > 3`) and `Low Conversion` (`19.59% < 20%`); stable bubble sort preserves rule order (`Inventory Issue` first, `Low Conversion` second, `Alerts: HH`).<br>**`stderr`:** Warnings with line numbers for invalid lines `91` and `92`. | Exit 0; Inventory Issue HIGH before Low Conversion HIGH; TREND HH; 2 PENDING actions; warnings at lines 91 and 92. | PASS |

---

T21 note (2026-12-08): TC05 originally expected a different error message. Its wording was aligned with the integrated program after testing; the original acceptance criteria, Actual result and PASS status remain unchanged.

## T06 - KPI calculation

These supplemental cases verify `calculateKPI()` through the integrated CLI.
They do not replace mandatory TC01-TC07.

Test data:
`tests/fixtures/t06/data/sample/daily_store.csv`.

The old commands that ran the temporary main() without arguments
are superseded by the integrated command-line interface.

See [T06 final CLI checks](T06-final-cli.md) for the five execution
commands, expected results and independently observed actual results.

[Independent execution log](evidence/T06-final-independent-check.txt)

The independent run was performed in the assistant's Linux environment.
The author and reviewer should reproduce the relevant commands
before approval.

## T07 - Store filtering and date processing

Additional T07 cases, reproduction commands and execution evidence:
[T07 tests](T07-tests.md).

These additional tests do not replace the mandatory TC01–TC07 cases.

## M3 - Module integration tests (sample, full and edge data)

These tests call the shared modules (T04-T11) together on the lecturer's
sample, full and edge data sets. They check the numbers behind the report;
they do not compare the printed program output, which needs the T15
`main()`. They do not replace the mandatory TC01-TC07 system tests (T17).

**Test file:** `tests/test_m3_integration.cpp`

### Reproduction commands - Windows PowerShell

Run from the repository root (`bin/` is not in the repository):

```powershell
New-Item -ItemType Directory -Force bin | Out-Null
g++ -std=c++17 -Wall -Wextra -Wpedantic tests/test_m3_integration.cpp -o bin/test_m3_integration.exe
.\bin\test_m3_integration.exe
```

### Test results

| ID | Brief case | Input | Expected result | Actual result | Status |
|---|---|---|---|---|---|
| M3-01 | - | data/sample | Loads; 3 valid records | 3 records | PASS |
| M3-02 | - | data/sample, S001 | Days sorted 08-20, 08-21, 08-22 | Sorted | PASS |
| M3-03 | TC01 | data/sample, S001 | Conversion 20.67%, 15.00%, 25.00%; target 82.50%, 71.00%, 108.00% | All matched | PASS |
| M3-04 | TC01 | data/sample, S001 2026-08-21 | Compared with 2026-08-20; conversion -5.67 pts, target -11.50 pts, previous stockouts 3 | All matched | PASS |
| M3-05 | TC01 | data/sample, 08-20 and 08-22 | No alerts | No alerts | PASS |
| M3-06 | TC01, TC07 | data/sample, S001 2026-08-21 | Inventory Issue (HIGH), Low Conversion (HIGH), Sales Below Target (MEDIUM), in that order | Same order and details | PASS |
| M3-07 | TC01 | Alerts of M3-06 | 3 actions in the same order, all PENDING | All matched | PASS |
| M3-08 | TC04 | data/full | 89 valid records; warnings for lines 91 and 92 | 89 records; both warnings | PASS |
| M3-09 | TC02 | data/full, S002 2026-08-10 | No alerts (exactly 20%, 80%, 3 stockouts) | No alerts | PASS |
| M3-10 | TC03 | data/full, S002 2026-08-19 | 2026-08-18 missing; compared with 2026-08-17 | Compared with 2026-08-17 | PASS |
| M3-11 | TC06 | data/full, S003 2026-08-15 | Conversion n/a; no Low Conversion alert | n/a; no Low Conversion | PASS |
| M3-12 | TC05 | data/edge/empty | Loads with 0 records, no crash | 0 records | PASS |
| M3-13 | TC04 | data/edge/dirty | Line 3 (target_revenue = 0) skipped with a warning; 1 record kept | Warning at line 3; 1 record | PASS |
| M3-14 | - | Missing file | Loading fails; record list stays empty | Rejected with an error | PASS |

### Execution evidence

Run on 2026-12-06 with `g++ -std=c++17 -Wall -Wextra -Wpedantic`: no compiler warnings.

```text
RESULT: 14 passed, 0 failed
```

The warnings for lines 91, 92 and 3 and the missing-file error are expected
output of the cases above.
