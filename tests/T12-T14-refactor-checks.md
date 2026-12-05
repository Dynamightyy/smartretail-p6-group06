# T12-T14 shared-module refactor checks

These additional checks do not replace mandatory P6 TC01-TC07.
The reporting module is in src/main.cpp, while the review-only executable
is tests/T12-T14-report-demo.cpp. T15's production main is not implemented
by this refactor.

## Preparation provenance

Prepared on 2026-12-05 from:

- PR #17 original reviewed head: ea933252f7f66a9e0746e8b1168956a381d61e79.
- Main: 98444160c49fdaa51cbf4fe50f58aca53f9e6dea (T08 merged).
- T11 dependency preview: the exact T11 block from PR #27,
  a771138d69ea5be6a48d385970cd289be8ba5e23.

PR #27 had not merged at preparation time. The dependency was assembled
locally for verification only. The application script requires T11 to be
present on origin/main; it never copies another member's T11 implementation
into this PR. The shared modules and production main are preserved from
origin/main.

## Reproduction - Windows PowerShell

Run at the repository root after dependencies and the refactor are applied:

```powershell
New-Item -ItemType Directory -Force bin | Out-Null
g++ -std=c++17 -Wall -Wextra src/main.cpp -o bin/p6.exe
g++ -std=c++17 -Wall -Wextra tests/report_tests.cpp -o bin/report_tests.exe
.\bin\report_tests.exe
g++ -std=c++17 -Wall -Wextra tests/T12-T14-report-demo.cpp -o bin/report_demo.exe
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

## Observed assistant preparation results

All listed production/test builds used C++17, -Wall and -Wextra with no
compiler diagnostics. Existing shared-module test files are not replaced.

| Check | Command / input | Expected | Observed in preparation |
| --- | --- | --- | --- |
| Report regressions | report_tests | 20 passing checks | Passed: 20; Failed: 0 |
| T07 regression | existing T07-date-processing-test.cpp | 11 passing checks | 11 passed; 0 failed |
| T08 regression | existing T08-compare-days-test.cpp | 15 passing checks | 15 passed; 0 failed |
| T11 regression | existing test_T11.cpp | Empty, single and multi cases pass | All 3 cases passed |
| Sample | report_demo data/sample S001 2026-08-21 | -5.67 / -11.50 points; previous 20.67%, 82.50%, 3 stockouts; HHM; 3 PENDING | Matched |
| Exact boundaries | report_demo data/full S002 2026-08-10 | No alerts | Matched; 0 actions |
| Missing calendar date | report_demo data/full S002 2026-08-19 | Previous 2026-08-17; +5.42 / +42.00 points | Matched |
| Zero visitors | report_demo data/full S003 2026-08-15 | N/A conversion/change; no Low Conversion for selected day | Matched |
| Dirty | report_demo data/edge/dirty S001 2026-08-20 | Invalid row warned/skipped; valid row reported | Matched |
| Empty | report_demo data/edge/empty S001 2026-08-21 | Clear error; no crash | Matched; exit 1 |

The full input loader emits expected warnings for invalid orders at line 91
and invalid target revenue at line 92. The lecturer's CSV files are unchanged.
The original 20 report tests use team-created in-memory records; only their
alert-detail expectations were aligned with the existing shared Alert.detail
contract. Formula/threshold/severity/status checks were not relaxed.

Independent exact-fraction calculations over the lecturer's full CSV also
matched these report-demo summaries:

| Store | HIGH days / total | Lowest valid conversion | Longest any-alert streak |
| --- | --- | --- | --- |
| S001 | 18 / 30 | 13.00%, 2026-08-13 | 6, 2026-08-10 to 2026-08-15 |
| S002 | 18 / 29 | 12.80%, 2026-08-25 | 4, 2026-08-16 to 2026-08-20 |
| S003 | 19 / 30 | 13.58%, 2026-08-09 | 7, 2026-08-17 to 2026-08-23 |

A separate team-created temporary fixture verified MEDIUM-only streaks,
calendar gaps, and earliest ties for the minimum and longest run.

Actual assistant preparation sample output:
[T12-T14-preparation-sample.txt](T12-T14-preparation-sample.txt).

## Contributor's execution evidence

Execution date: 2026-12-05
Environment: Windows PowerShell 5.1
Compiler command: g++ -std=c++17 -Wall -Wextra

Actual results:
- Production and report test builds completed without visible compiler diagnostics.
- T12-T14 report tests: 20 passed, 0 failed.
- T07 tests: 11 passed, 0 failed.
- T08 tests: 15 passed, 0 failed.
- T11 tests: all 3 cases passed.
- Sample S001 report matched the expected KPIs, HHM alert codes,
  3 PENDING actions and summary.
- Full S002 on 2026-08-19 used 2026-08-17 as the previous date;
  changes were +5.42 and +42.00 percentage points.
- Full S003 on 2026-08-15 displayed N/A conversion and only
  the Sales Below Target alert.
- Dirty input produced a validation warning and a report.
- Empty input displayed the no-data error and returned to PowerShell.

Terminal screenshots were captured as supporting evidence.
## Remaining integration

T15 must connect the report functions in the production entry point and
verify the exact README commands and complete P6 TC01-TC07 output on main.
The separate report demo is a module-verification tool, not proof of M3
completion. T20/T22 and architecture owners must reconcile final documents
with the actual integrated program.
