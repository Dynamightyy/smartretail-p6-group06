# T07 - Date-processing tests

These are additional tests for T07. They do not replace the project's
mandatory TC01-TC07 table. Lecturer-provided data is not modified.
The mixed-store fixture is created in memory inside the test driver.

## Commands - Windows PowerShell

Run from the repository root after adding the T07 functions:

```powershell
New-Item -ItemType Directory -Force bin | Out-Null
g++ -std=c++17 -Wall -Wextra src/main.cpp -o bin/p6.exe
.\bin\p6.exe

g++ -std=c++17 -Wall -Wextra tests/T07-date-processing-test.cpp -o bin/t07_tests.exe
.\bin\t07_tests.exe
```

## Commands - Linux / Git Bash

```bash
mkdir -p bin
g++ -std=c++17 -Wall -Wextra src/main.cpp -o bin/p6
./bin/p6
g++ -std=c++17 -Wall -Wextra tests/T07-date-processing-test.cpp -o bin/t07_tests
./bin/t07_tests
```

The test driver includes src/main.cpp after renaming its temporary main
with a preprocessor macro. Compile the driver alone as shown; do not also
list src/main.cpp as a second translation unit in the test build command.
All production functions remain in src/main.cpp.

## Cases and preparation-run results

All cases below run with `bin/t07_tests` (Linux) or `bin/t07_tests.exe`
(Windows). Each result is identified by T07-01 through T07-11 in stdout.
The recorded preparation run used g++ 14.2, C++17, -Wall and -Wextra on
Linux. The author must run the commands locally before submitting the PR
and append the observed output or link to the execution evidence.

| ID | Scenario / input | Input command (repository root) | Expected | Actual in preparation run | Pass/Fail |
| --- | --- | --- | --- | --- | --- |
| T07-01 | Interleaved S001/S002 records; filter S001 | `./bin/t07_tests` (Linux/Git Bash), `.\bin\t07_tests.exe` (PowerShell) | Only 3 S001 records | 3 S001 records | Pass |
| T07-02 | Unsorted S001 dates 22, 20, 25 August | `./bin/t07_tests` (Linux/Git Bash), `.\bin\t07_tests.exe` (PowerShell) | 20, 22, 25 August | Correct order | Pass |
| T07-03 | Filter and sort the copied vector | `./bin/t07_tests` (Linux/Git Bash), `.\bin\t07_tests.exe` (PowerShell) | Original mixed vector unchanged | Unchanged | Pass |
| T07-04 | Search first, middle and last dates | `./bin/t07_tests` (Linux/Git Bash), `.\bin\t07_tests.exe` (PowerShell) | Indices 0, 1 and 2 | 0, 1 and 2 | Pass |
| T07-05 | Missing dates before, between and after stored dates | `./bin/t07_tests` (Linux/Git Bash), `.\bin\t07_tests.exe` (PowerShell) | -1 in each case | -1 in each case | Pass |
| T07-06 | S001 selected date 22 August; S002 has 21 August | `./bin/t07_tests` (Linux/Git Bash), `.\bin\t07_tests.exe` (PowerShell) | Previous S001 date is 20 August | 20 August | Pass |
| T07-07 | First record, selected index -1, out-of-range index | `./bin/t07_tests` (Linux/Git Bash), `.\bin\t07_tests.exe` (PowerShell) | Previous index -1 | -1 | Pass |
| T07-08 | Unknown store; empty vector | `./bin/t07_tests` (Linux/Git Bash), `.\bin\t07_tests.exe` (PowerShell) | Empty result; searches return -1 safely | Expected empty/-1 results | Pass |
| T07-09 | One available date | `./bin/t07_tests` (Linux/Git Bash), `.\bin\t07_tests.exe` (PowerShell) | Found at 0; no previous date; missing date -1 | Expected results | Pass |
| T07-10 | Lecturer sample; S001 2026-08-21 | `./bin/t07_tests` (Linux/Git Bash), `.\bin\t07_tests.exe` (PowerShell) | Selected index 1; previous date 2026-08-20 | Expected results | Pass |
| T07-11 | Lecturer full; S002 2026-08-19 | `./bin/t07_tests` (Linux/Git Bash), `.\bin\t07_tests.exe` (PowerShell) | 89 valid total rows, 29 S002 rows; previous date 2026-08-17 | Expected results | Pass |

Preparation-run summary:

```text
T07 RESULT: 11 passed, 0 failed
```

The full CSV contains two intentionally invalid rows. The existing loader
prints warnings for invalid orders at line 91 and invalid target revenue
at line 92; these warnings are expected and do not indicate a T07 failure.
The existing sample KPI output remains 20.67%/82.50%, 15.00%/71.00%, and
25.00%/108.00% for the three sample dates.

## Latest assistant preparation check — 2026-12-04

Base: repository main commit `59036fc0331491dd6ffbf3492cd318662a96209a`,
with only the supplied T07 function block added to `src/main.cpp`.
Both the production source and T07 driver compiled using g++ 14.2.0,
C++17, `-Wall -Wextra`, with no compiler diagnostics.

Observed result:

```text
T07 RESULT: 11 passed, 0 failed
```

The preparation check includes lecturer sample and full data. The existing
sample KPI output remained unchanged. This is the assistant's check;
the author's local execution evidence belongs in the next section.

## Author's local execution evidence

### Actual execution evidence

The T07 test driver compiled with C++17, -Wall and -Wextra.
All 11 checks passed, with 0 failures.

![T07 local test execution results](T07-test-results.png)
Keep any failing results visible and record their cause and fix.
