# T12-T14 shared-module refactor checks

These additional checks do not replace mandatory P6 TC01-TC07.
The reporting module is in src/main.cpp, while the review-only executable
is tests/T12-T14-report-demo.cpp. T15's production main is not implemented
by this refactor.

## Reproduction - Windows PowerShell

Run at the repository root after dependencies and the refactor are applied:

```powershell
New-Item -ItemType Directory -Force bin | Out-Null
g++ -std=c++17 -Wall -Wextra -Wpedantic src/main.cpp -o bin/p6.exe
g++ -std=c++17 -Wall -Wextra -Wpedantic tests/report_tests.cpp -o bin/report_tests.exe
.\bin\report_tests.exe
g++ -std=c++17 -Wall -Wextra -Wpedantic tests/T12-T14-report-demo.cpp -o bin/report_demo.exe
.\bin\report_demo.exe data/sample S001 2026-08-21
.\bin\report_demo.exe data/full S002 2026-08-10
.\bin\report_demo.exe data/full S002 2026-08-19
.\bin\report_demo.exe data/full S003 2026-08-15
.\bin\report_demo.exe data/edge/dirty S001 2026-08-20
.\bin\report_demo.exe data/edge/empty S001 2026-08-21
```

Compile each test driver alone: it includes production definitions through
UNIT_TEST. Do not also list src/main.cpp in the driver build command.
The empty-data command is expected to return exit code 1 with a clear
no-data message. That expected error is not a crash.

## Results (2026-12-06)

All builds used `g++ -std=c++17 -Wall -Wextra -Wpedantic` with no compiler
diagnostics. The print functions now take an `ostream&`, return `bool` and
print errors to `cerr`, so the tests need no pointers, templates or lambdas.

| Check | Command / input | Expected | Actual | Status |
| --- | --- | --- | --- | --- |
| Report tests | report_tests | 18 checks, incl. exact section 6 output | Passed: 18; Failed: 0 | PASS |
| T07 regression | T07-date-processing-test.cpp | 11 passing checks | 11 passed; 0 failed | PASS |
| T08 regression | T08-compare-days-test.cpp | 15 passing checks | 15 passed; 0 failed | PASS |
| T09-T11 regression | test_T09/T10/T11.cpp | All cases pass | All passed | PASS |
| Sample (TC01) | report_demo data/sample S001 2026-08-21 | Identical to section 6 | Identical ([output](T12-T14-preparation-sample.txt)) | PASS |
| Exact thresholds (TC02) | report_demo data/full S002 2026-08-10 | No alerts | No alerts; 0 waiting | PASS |
| Missing date (TC03) | report_demo data/full S002 2026-08-19 | Compared with 2026-08-17; streak 08-16 -> 08-20 | Compared with 2026-08-17 (up 5.42 / up 42.00 pts); streak 4 days 08-16 -> 08-20 | PASS |
| Zero visitors (TC06) | report_demo data/full S003 2026-08-15 | n/a conversion; no Low Conversion; not lowest | n/a; only Sales Below Target; lowest is 2026-08-09 | PASS |
| Dirty (TC04) | report_demo data/edge/dirty S001 2026-08-20 | Line 3 warned and skipped; report printed | Warning at line 3; report printed | PASS |
| Empty (TC05) | report_demo data/edge/empty S001 2026-08-21 | Clear error; no crash | "Error: No data found..." on cerr; exit 1 | PASS |

The full input loader warns about invalid orders at line 91 and invalid
target revenue at line 92. The lecturer's CSV files are unchanged.

Summary on the full data set:

| Store | Days with HIGH alerts | Lowest conversion | Longest alert streak |
| --- | --- | --- | --- |
| S001 | 18/30 | 2026-08-13 (13.00%) | 6 days (2026-08-10 -> 2026-08-15) |
| S002 | 18/29 | 2026-08-25 (12.80%) | 4 days (2026-08-16 -> 2026-08-20) |
| S003 | 19/30 | 2026-08-09 (13.58%) | 7 days (2026-08-17 -> 2026-08-23) |

## Remaining integration

T15 must connect the report functions in the production entry point and
verify the exact README commands and complete P6 TC01-TC07 output on main.
The separate report demo is a module-verification tool, not proof of M3
completion. T20/T22 and architecture owners must reconcile final documents
with the actual integrated program.
