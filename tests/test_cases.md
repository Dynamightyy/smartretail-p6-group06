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

## M3 - TC01 Integration Testing

These integration tests verify the existing SmartRetail P6 components using the official sample CSV and selected boundary conditions. They complement the existing T06-T11 unit tests.

**Test file:** `tests/test_m3_integration.cpp`

### Reproduction commands - Windows PowerShell

Run from the repository root:

```powershell
g++ -std=c++17 -Wall -Wextra -Wpedantic tests/test_m3_integration.cpp -o bin/test_m3_integration.exe
.\bin\test_m3_integration.exe
```

### Test results

| ID | Scenario | Expected result | Actual result | Status |
|---|---|---|---|---|
| M3-01 | Load sample CSV | CSV loads successfully | Loaded successfully | PASS |
| M3-02 | Sample record count | 3 valid records | 3 valid records | PASS |
| M3-03 | Dates and store IDs | Dates 2026-08-20 to 2026-08-22; store S001 | All values matched | PASS |
| M3-04 | Sample KPIs | Conversion 20.67%, 15.00%, 25.00%; target 82.50%, 71.00%, 108.00% | All assertions passed | PASS |
| M3-05 | Healthy sample days | No alerts on first and third days | No alerts generated | PASS |
| M3-06 | Second-day alerts | 3 alerts with expected severity, details and order | All assertions passed | PASS |
| M3-07 | Proposed actions | 3 expected actions with PENDING status | All assertions passed | PASS |
| M3-08 | Zero visitors | Undefined conversion, 100% target achievement, no alerts | All assertions passed | PASS |
| M3-09 | Exact thresholds | No alerts at conversion 20%, target achievement 80%, stockouts 3 | No alerts generated | PASS |
| M3-10 | Missing CSV | Loading fails; record list stays empty | Missing file rejected | PASS |

### Execution evidence

Compiled using C++17 with `-Wall -Wextra -Wpedantic`.

```text
RESULT: 10 passed, 0 failed
Exit code: 0
```

The missing-file error printed during M3-10 is expected.

Tests were executed manually from the repository root. These checks do not constitute full end-to-end testing or coverage of the full and edge datasets.
