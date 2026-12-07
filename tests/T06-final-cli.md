# T06 - Final CLI fixture verification

Source checkpoint: `main` commit `d6255f3c7a3d1c09d3bb255d435cc6f1d762f62c`.
The fixture is [daily_store.csv](fixtures/t06/data/sample/daily_store.csv).
No lecturer-provided dataset is modified.

## Commands - Windows PowerShell

Run from the repository root:

```powershell
New-Item -ItemType Directory -Force bin | Out-Null
g++ -std=c++17 -Wall -Wextra -Wpedantic src/main.cpp -o bin/p6.exe
.\bin\p6.exe tests/fixtures/t06/data/sample S001 2026-08-20
.\bin\p6.exe tests/fixtures/t06/data/sample S001 2026-08-21
.\bin\p6.exe tests/fixtures/t06/data/sample S001 2026-08-22
.\bin\p6.exe tests/fixtures/t06/data/sample S001 2026-08-23
.\bin\p6.exe tests/fixtures/t06/data/sample S001 2026-08-24
```

Select the date shown in each command and inspect its DAILY STORE REPORT.
The report also prints TREND/SUMMARY over all five fixture dates.

## Expected and actual results

The actual results below were independently observed in the assistant's
Linux execution environment against the pinned source and exact fixture.
They are not presented as a run on the student's Windows machine.
Build command: `g++ -std=c++17 -Wall -Wextra -Wpedantic src/main.cpp -o bin/p6`.
All five executions returned 0; the build emitted no compiler warnings.
Thu Hoai/reviewer should reproduce the Windows commands before approval.

Expected/Actual cells list conversion first, then target achievement.

| ID | Selected date | Expected | Independently observed actual | Status |
| --- | --- | --- | --- | --- |
| T06-KPI-01 | 2026-08-20 | 20.67%; 82.50% | 20.67%; 82.50% | PASS |
| T06-KPI-02 | 2026-08-21 | 15.00%; 71.00% | 15.00%; 71.00% | PASS |
| T06-KPI-03 | 2026-08-22 | 25.00%; 108.00% | 25.00%; 108.00% | PASS |
| T06-KPI-04 | 2026-08-23 | n/a; 0.00% | n/a; 0.00% | PASS |
| T06-KPI-05 | 2026-08-24 | 0.00%; 0.00% | 0.00%; 0.00% | PASS |

[Compiler, source identity, commands, stdout/stderr and exit codes](evidence/T06-final-independent-check.txt)

The old T06 screenshot and commands describe the earlier temporary main().
The CLI commands above supersede the old working-directory workaround.
These five supplemental cases do not replace TC01-TC07.

## AI assistance

ChatGPT assisted with adapting commands to the T15 CLI and independently
building/running this fixture. Thu Hoai remains responsible for reviewing,
understanding and reproducing the submitted work.
