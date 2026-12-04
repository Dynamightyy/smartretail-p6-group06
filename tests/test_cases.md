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

---

## T12-T14 Reporting Tests (PR #17)

## 1. Testing Environment

- Language: C++
- C++ Standard: C++17
- Compiler: g++
- Test framework: Custom C++ test harness
- Test source: `tests/report_tests.cpp`
- Production source tested: `src/main.cpp`

### Build and Run

Run the following commands from the repository root using PowerShell:

```powershell
New-Item -ItemType Directory -Force bin | Out-Null

g++ -std=c++17 -Wall -Wextra tests/report_tests.cpp -o bin\report_tests.exe
.\bin\report_tests.exe
```

The test harness can also be executed through Git Bash using:

```bash
bash tests/run_tests.sh
```

## 2. Test Data

The report tests use four in-memory records for store `S001`, dated from 2026-08-20 to 2026-08-23.

The test data includes:
- A record with exactly 3 stockout products.
- A record with 5 stockout products and a conversion rate of 15%.
- A record with no alert conditions.
- A record with zero visitors and 4 stockout products.

These records are created directly in `tests/report_tests.cpp`. The report tests do not load CSV files.

## 3. Test Cases and Results

| Test ID | Test Description | Expected Result | Status |
|---|---|---|---|
| RPT01 | T12: Detect HIGH Inventory Issue | Display `[HIGH] Inventory Issue` when stockouts exceed 3 | PASSED |
| RPT02 | T12: Display requested date | Display the selected report date | PASSED |
| RPT03 | T12: Select a date with no available data | Display a clear error message | PASSED |
| RPT04 | T12: Zero visitors | Display N/A for conversion rate | PASSED |
| RPT05 | T13: Check trend date ordering | Display records in ascending date order | PASSED |
| RPT06 | T13: Display consecutive alert codes | Display `HHM` without separators | PASSED |
| RPT07 | T13: Check available-day count | Display 4 available days | PASSED |
| RPT08 | T13: Select a store with no records | Display a clear error message | PASSED |
| RPT09 | T14: Count available records | Return 4 total days | PASSED |
| RPT10 | T14: Count HIGH-alert days | Return 2 HIGH-alert days | PASSED |
| RPT11 | T14: Find the lowest valid conversion rate | Return 15.00% on 2026-08-21 | PASSED |
| RPT12 | T14: Calculate the longest alert streak | Return a 1-day streak from 2026-08-21 to 2026-08-21 | PASSED |
| RPT13 | T14: Print summary statistics | Display all summary statistics correctly | PASSED |
| RPT14 | T14: Select a store with no records | Return an empty summary without crashing | PASSED |

## 4. Test Execution Results

The test harness was compiled and executed successfully using PowerShell.

```text
===== TEST SUMMARY =====
Passed: 14
Failed: 0
```

All 14 test cases passed.

## 5. Testing Scope and Limitations

- The tests verify selected T12, T13, and T14 report functions.
- The tests use in-memory data and compile `src/main.cpp` with the test harness.
- CSV loading, file handling, and full-dataset integration are not covered by this report test suite.
- The test suite covers representative normal and edge cases but does not represent exhaustive system-wide testing.

## 6. Conclusion

The T12-T14 report test suite successfully verifies 14 test cases covering selected daily KPI report, trend report, and summary report behaviors. All current test cases passed with zero failures. The tests can be reproduced using the documented build and run commands.

## 7. CSV Data Loader Integration Tests

The CSV integration tests use the actual datasets in the repository.

The test program `tests/csv_loader_test.cpp` includes `src/main.cpp` and invokes `loadDailyStore()` to verify CSV loading independently from the report unit tests.

### Build and Run

Run the following commands from the repository root using PowerShell:

```powershell
New-Item -ItemType Directory -Force bin | Out-Null
g++ -std=c++17 -Wall -Wextra tests/csv_loader_test.cpp -o bin\csv_loader_test.exe

.\bin\csv_loader_test.exe data\sample\daily_store.csv
.\bin\csv_loader_test.exe data\full\daily_store.csv
.\bin\csv_loader_test.exe data\edge\dirty\daily_store.csv
.\bin\csv_loader_test.exe data\edge\empty\daily_store.csv
```

### Test Results

| Test ID | Dataset | Expected Result | Actual Result | Status |
|---|---|---|---|---|
| CSV01 | data/sample/daily_store.csv | Load 3 valid records | Loader returned true, 3 records | VERIFIED |
| CSV02 | data/full/daily_store.csv | Load valid records and skip invalid rows | Loader returned true, 89 records; 2 invalid rows skipped (lines 91 and 92) | VERIFIED |
| CSV03 | data/edge/dirty/daily_store.csv | Skip invalid rows and retain valid records | Loader returned true, 1 record; 1 invalid row skipped (line 3) | VERIFIED |
| CSV04 | data/edge/empty/daily_store.csv | Load successfully with 0 valid records | Loader returned true, 0 records | VERIFIED |

### CSV Integration Test Summary

- Total CSV integration test scenarios: 4
- All 4 scenarios produced the expected observed output.

The empty dataset returns `true` with an empty records vector. The current loader therefore accepts the file even though it contains no valid data records.

**Note:** `csv_loader_test.cpp` currently prints the loader result and record count but does not contain automated assertions. The results above are manually verified against the observed output.

### Combined Testing Summary

- Report unit tests: 14 passed, 0 failed.
- CSV integration scenarios: 4 manually verified.
- Total: 17 test scenarios documented.

The report unit tests and CSV integration tests were executed separately. The CSV integration tests verify the Data Loader and do not represent a full end-to-end test of the complete application.
