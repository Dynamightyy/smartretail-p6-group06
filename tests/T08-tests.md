# T08 - Comparison tests

These are additional task tests; they do not replace mandatory TC01-TC07.
All production implementation remains in `src/main.cpp`.

## Data provenance and preconditions

- T08-01 through T08-04 use the lecturer's `data/sample/daily_store.csv`.
- T08-13 uses the lecturer's `data/full/daily_store.csv`.
- Unknown-store/date and invalid-index checks use the sample or an empty vector.
- Other boundary fixtures are team-created records in memory inside the test
  driver. Small VND values isolate the ratios; no lecturer CSV is edited.
- Records are validated, filtered to one store and sorted before comparison.
  A zero target is rejected by the loader, rather than passed to T06/T08.

The test driver calls the T06 and T07 production functions as dependencies.
It checks unrounded double values with an absolute tolerance of 1e-8.

## Commands - Windows PowerShell

Run from the repository root:

```powershell
New-Item -ItemType Directory -Force bin | Out-Null
g++ -std=c++17 -Wall -Wextra src/main.cpp -o bin/p6.exe
.\bin\p6.exe

g++ -std=c++17 -Wall -Wextra tests/T08-compare-days-test.cpp -o bin/t08_tests.exe
.\bin\t08_tests.exe

g++ -std=c++17 -Wall -Wextra tests/T08-comparison-demo.cpp -o bin/t08_demo.exe
.\bin\t08_demo.exe
```

## Commands - Linux / Git Bash

```bash
mkdir -p bin
g++ -std=c++17 -Wall -Wextra src/main.cpp -o bin/p6
./bin/p6
g++ -std=c++17 -Wall -Wextra tests/T08-compare-days-test.cpp -o bin/t08_tests
./bin/t08_tests
g++ -std=c++17 -Wall -Wextra tests/T08-comparison-demo.cpp -o bin/t08_demo
./bin/t08_demo
```

The test/demo define UNIT_TEST before including src/main.cpp. Compile each
driver alone as shown; do not additionally list src/main.cpp in that test
build command. The normal production build still compiles src/main.cpp alone.

## Cases and assistant preparation results

The commands below produce one named PASS/FAIL per case and a nonzero exit
status if any assertion fails. The current production entry point remains
a CSV/KPI demonstration; these drivers exercise T08 before T15 integration.

| ID | Scenario / input | Input command (repository root) | Expected | Actual in assistant preparation | Pass/Fail |
| --- | --- | --- | --- | --- | --- |
| T08-01 | Lecturer sample: S001 2026-08-21 | `./bin/t08_tests` (Linux/Git Bash), `.\bin\t08_tests.exe` (PowerShell) | Current 15%/71%, previous 20.666666...%/82.5%; stockouts 5 vs 3 | PASS T08-01 | Pass |
| T08-02 | Sample signed changes | `./bin/t08_tests` (Linux/Git Bash), `.\bin\t08_tests.exe` (PowerShell) | -17/3 conversion points; -11.5 target points; retain unrounded values | PASS T08-02 | Pass |
| T08-03 | Sample S001 2026-08-22 | `./bin/t08_tests` (Linux/Git Bash), `.\bin\t08_tests.exe` (PowerShell) | Previous 2026-08-21; conversion +10 points, target +37 points | PASS T08-03 | Pass |
| T08-04 | First available date | `./bin/t08_tests` (Linux/Git Bash), `.\bin\t08_tests.exe` (PowerShell) | Current KPIs available; hasPrevious=false; no invented zero comparison | PASS T08-04 | Pass |
| T08-05 | Unknown store and missing requested date | `./bin/t08_tests` (Linux/Git Bash), `.\bin\t08_tests.exe` (PowerShell) | currentFound=false; no crash | PASS T08-05 | Pass |
| T08-06 | Empty vector, -1 and out-of-range index | `./bin/t08_tests` (Linux/Git Bash), `.\bin\t08_tests.exe` (PowerShell) | currentFound=false; no out-of-bounds access | PASS T08-06 | Pass |
| T08-07 | In-memory interleaved stores with a date gap | `./bin/t08_tests` (Linux/Git Bash), `.\bin\t08_tests.exe` (PowerShell) | S001 2026-08-22 uses S001 2026-08-20, not S002 2026-08-21 | PASS T08-07 | Pass |
| T08-08 | Current day has zero visitors | `./bin/t08_tests` (Linux/Git Bash), `.\bin\t08_tests.exe` (PowerShell) | Conversion change unavailable; target difference -30 points | PASS T08-08 | Pass |
| T08-09 | Previous day has zero visitors | `./bin/t08_tests` (Linux/Git Bash), `.\bin\t08_tests.exe` (PowerShell) | Conversion change unavailable; target difference +40 points | PASS T08-09 | Pass |
| T08-10 | Both days have zero visitors | `./bin/t08_tests` (Linux/Git Bash), `.\bin\t08_tests.exe` (PowerShell) | Conversion change unavailable; target difference +10 points | PASS T08-10 | Pass |
| T08-11 | Current day has positive visitors and zero orders | `./bin/t08_tests` (Linux/Git Bash), `.\bin\t08_tests.exe` (PowerShell) | Conversion is valid 0%; conversion change -20 points | PASS T08-11 | Pass |
| T08-12 | Equal daily KPIs with different raw values | `./bin/t08_tests` (Linux/Git Bash), `.\bin\t08_tests.exe` (PowerShell) | Both changes are valid zero values | PASS T08-12 | Pass |
| T08-13 | Lecturer full: S002 2026-08-19 | `./bin/t08_tests` (Linux/Git Bash), `.\bin\t08_tests.exe` (PowerShell) | Previous 2026-08-17; conversion 65/12 points; target 39900001/950000 points | PASS T08-13 | Pass |
| T08-14 | Target revenue changes between days | `./bin/t08_tests` (Linux/Git Bash), `.\bin\t08_tests.exe` (PowerShell) | Use each day's target: target +70 points, conversion -10 points | PASS T08-14 | Pass |
| T08-15 | Revenue exceeds 32-bit integer range | `./bin/t08_tests` (Linux/Git Bash), `.\bin\t08_tests.exe` (PowerShell) | Long long revenue preserved; target difference +5 points | PASS T08-15 | Pass |

## Preparation run

Preparation date: 2026-12-04. Base: main commit
`648c7ecd667c2695f090021b34d2b52c0bc64c93`, with only the supplied T08
type/function inserted after T07. The production program, T08 test and T08
demo built with C++17, -Wall and -Wextra without compiler diagnostics.

Observed test summary:

```text
T08 RESULT: 15 passed, 0 failed
```

The full-data test emits the existing loader warnings for invalid orders
at line 91 and invalid target revenue at line 92. These are expected input
validation warnings, not T08 failures.

Observed focused demo output:

```text
Current date: 2026-08-21
Previous date: 2026-08-20
Conversion change: -5.67 pts
Target achievement change: -11.50 pts
Stockouts: 5 (previous 3)
```

### Independent arithmetic check for the full-data gap

The original full-data rows are:

```csv
2026-08-17,S002,120,26,67099999,95000000,1
2026-08-19,S002,192,52,107000000,95000000,6
```

August 18 is absent for S002. Using exact fractions independently from the
C++ program gives conversion change 65/12 = 5.416666... points and target
change 39900001/950000 = 42.000001052631... points. Display rounds these to
+5.42 and +42.00 points. The 67,099,999 VND value must not be rounded or
edited in the lecturer's CSV.

## Author's local execution evidence

Execution date: 2026-12-04
Environment: Visual Studio Code integrated terminal — Windows PowerShell
Compiler: g++
Compilation flags used for the demo and T07 test driver:
`-std=c++17 -Wall -Wextra`

The local execution results confirm that all 15 T08 checks and
all 11 T07 regression checks passed.

Observed test summaries:

```text
T08 RESULT: 15 passed, 0 failed
T07 RESULT: 11 passed, 0 failed
```

Observed T08 demo output:

```text
Current date: 2026-08-21
Previous date: 2026-08-20
Conversion change: -5.67 pts
Target achievement change: -11.50 pts
Stockouts: 5 (previous 3)
```

The full-data tests produced the expected validation warnings:

```text
Warning: Invalid orders at line 91
Warning: Invalid target_revenue at line 92
```

These warnings identify invalid input records in the full dataset.
They are expected validation messages, and both test suites
completed with zero failed checks.

Screenshot of the local execution:

![Local T08 tests, comparison demo and T07 regression results](../docs/images/T08-local-test-results.png)
