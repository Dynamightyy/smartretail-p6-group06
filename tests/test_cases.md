# Test cases and results 
| RPT14 | T13: Verify consecutive severity codes | Display HHM for S001 on 2026-08-21 without separators | PASSED |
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
