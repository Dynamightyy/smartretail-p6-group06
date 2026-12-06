# Test cases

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
