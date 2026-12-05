# Test cases

## Mandatory System Tests (TC01–TC07)

These seven end-to-end test cases verify the required SmartRetail P6 specifications against `data/sample`, `data/full`, `data/edge/dirty`, and `data/edge/empty`[cite: 5, 9, 10].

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

*(Note: In the current repository snapshot, the empty edge dataset folder is named `data/edge/emty` instead of `data/edge/empty`; rename or align the folder path before running TC05[cite: 4].)*

### Test matrix (`TC01–TC07`)

| ID | Scenario | Command | Expected Output File | Key Expected Verification | Actual Result (T18) | Status (T18) |
| --- | --- | --- | --- | --- | --- | --- |
| **TC01** | Sample dataset baseline (`S001`, `2026-08-21`) | `./bin/p6 data/sample S001 2026-08-21` | `tests/expected/TC01.txt` | Matches brief Section 6: Conv `15.00%` (`down 5.67 pts`), Target `71.00%` (`down 11.50 pts`), 3 alerts (`HHM`), 3 `PENDING` actions, HIGH days `1/3`, lowest conv `2026-08-21 (15.00%)`, streak `1 days (2026-08-21 -> 2026-08-21)`[cite: 9]. | Pending | Pending |
| **TC02** | Exact boundary thresholds (`S002`, `2026-08-10`) | `./bin/p6 data/full S002 2026-08-10` | `tests/expected/TC02.txt` | `stockouts = 3`, `Conv = 20.00%`, `Target = 80.00%` sit strictly on all 3 thresholds; **0 alerts** and **0 proposed actions** generated (`Alerts: -` in TREND)[cite: 7, 9]. | Pending | Pending |
| **TC03** | Missing calendar date (`S002`, `2026-08-19`, missing `2026-08-18`) | `./bin/p6 data/full S002 2026-08-19` | `tests/expected/TC03.txt` | Compares `2026-08-19` against previous available date `2026-08-17` (`Conv: 27.08%` vs `21.67%`, `up 5.42 pts`; `Target: 112.63%` vs `70.63%`, `up 42.00 pts`; `stockouts: 6` vs `1`); SUMMARY alert streak bridges across missing `08-18` (`4 days: 2026-08-16 -> 2026-08-20`)[cite: 10]. | Pending | Pending |
| **TC04** | Invalid rows (negative values & `target_revenue = 0`) | `./bin/p6 data/full S001 2026-08-21` and `./bin/p6 data/edge/dirty` | `tests/expected/TC04.txt` | Skips invalid rows and prints `cerr` warnings with line numbers (lines `91` & `92` in `data/full`; line `3` in `data/edge/dirty`), continues running, and reports valid `2026-08-20` record (`Conv: n/a`, `Target: 0.00%`, `MEDIUM` alert)[cite: 6, 10]. | Pending | Pending |
| **TC05** | Empty dataset (header only, 0 valid rows) | `./bin/p6 data/edge/empty` | `tests/expected/TC05.txt` | Prints a clear error message stating no usable data is available and exits cleanly without crashing[cite: 6, 10]. | Pending | Pending |
| **TC06** | Zero visitors (`S003`, `2026-08-15`, `visitors = 0`) | `./bin/p6 data/full S003 2026-08-15` | `tests/expected/TC06.txt` | Prints `Conversion Rate: n/a` without dividing by zero, triggers no `Low Conversion` alert (only `MEDIUM: Sales Below Target`), and excludes `2026-08-15` from SUMMARY lowest conversion (`2026-08-09 (13.58%)`)[cite: 6, 7, 10]. | Pending | Pending |
| **TC07** | Two equal-severity `HIGH` alerts (`S001`, `2026-08-04`) | `./bin/p6 data/full S001 2026-08-04` | `tests/expected/TC07.txt` | Triggers `Inventory Issue` (`5 > 3`) and `Low Conversion` (`19.59% < 20%`); stable bubble sort preserves rule order (`Inventory Issue` first, `Low Conversion` second, `Alerts: HH`)[cite: 7, 10]. | Pending | Pending |

---

## T06 - KPI calculation

These are additional tests for calculateKPI().
They do not replace the project's mandatory TC01-TC07 tests.

Test data:
`tests/fixtures/t06/data/sample/daily_store.csv`

The first three records reproduce the lecturer's sample.
The last two are team-created boundary cases.
Lecturer-provided CSV files are unchanged.

### Reproduction commands - Windows PowerShell

Start from the repository root:

```powershell
g++ -std=c++17 -Wall -Wextra src/main.cpp -o p6.exe
.\p6.exe

Push-Location tests/fixtures/t06
..\..\..\p6.exe
Pop-Location
```

The first run reads the lecturer's three sample records.
The second run reads the five-record KPI fixture.

The commands below target the current T06 main(), which reads
data/sample/daily_store.csv relative to the working directory.
Update the commands when the final command-line interface is integrated.

### Results

For the Input column below, run `..\..\..\p6.exe` from
`tests/fixtures/t06` and inspect the specified date.

| ID | Scenario | Input command | Expected | Actual | Pass/Fail |
| --- | --- | --- | --- | --- | --- |
| T06-KPI-01 | Sample, 2026-08-20 | `..\..\..\p6.exe` | Conversion 20.67%; target achievement 82.50% | Conversion 20.67%; target achievement 82.50% | Pass |
| T06-KPI-02 | Sample, 2026-08-21 | `..\..\..\p6.exe` | Conversion 15.00%; target achievement 71.00% | Conversion 15.00%; target achievement 71.00% | Pass |
| T06-KPI-03 | Sample, 2026-08-22 | `..\..\..\p6.exe` | Conversion 25.00%; target achievement 108.00% | Conversion 25.00%; target achievement 108.00% | Pass |
| T06-KPI-04 | Zero visitors, 2026-08-23 | `..\..\..\p6.exe` | Conversion n/a; target achievement 0.00%; no division by zero | Conversion n/a; target achievement 0.00%; program completed normally | Pass |
| T06-KPI-05 | Positive visitors and zero orders, 2026-08-24 | `..\..\..\p6.exe` | Conversion 0.00%; target achievement 0.00% | Conversion 0.00%; target achievement 0.00% | Pass |

### Execution evidence

Compiled with:
`g++ -std=c++17 -Wall -Wextra src/main.cpp -o p6.exe`

The screenshots below show the build and the five T06 KPI test results.
<img width="959" height="561" alt="image" src="https://github.com/user-attachments/assets/89c84bb2-6e5b-4213-9db4-c265873beb1a" />

## T07 - Store filtering and date processing

Additional T07 cases, reproduction commands and execution evidence:
[T07 tests](T07-tests.md).

These additional tests do not replace the mandatory TC01–TC07 cases.
