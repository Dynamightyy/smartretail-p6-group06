# T19 — Live Demo Plan (FINAL)

**Project:** SmartRetail P6 — Store Intelligence & Alert Engine  
**Group:** 06  
**Branch for this documentation:** `feature/final-t19-presentation`  
**Environment:** Windows PowerShell, `g++` (C++17)

## 1. Prepare the demonstration

Open VS Code at the **GitHub-linked repository**, not the separate `M2 Group Project` draft folder:

```text
D:\my file\my document\College\Subjects\Fundamentals of Programming\smartretail-p6-group06
```

Run in the repository root:

```powershell
New-Item -ItemType Directory -Force bin | Out-Null
g++ -std=c++17 -Wall -Wextra -Wpedantic src/main.cpp -o bin/p6.exe
if ($LASTEXITCODE -ne 0) { throw "Build failed" }
Write-Host "BUILD SUCCESS"
```

**Observed in the supplied local run:** Build succeeded; no compiler diagnostics appeared. If the build fails during the presentation, do not continue with an old executable.

## 2. Main demo — approximately 3 minutes

| Order | PowerShell command | Expected evidence | Suggested time |
| --- | --- | --- | --- |
| 1. Normal case (TC01) | `.\bin\p6.exe data/sample S001 2026-08-21` | 15.00% conversion; 71.00% target; HIGH Inventory, HIGH Low Conversion, MEDIUM Sales Below Target; three PENDING actions; three-day TREND; 1/3 HIGH-alert days | 90 s |
| 2. Boundary case (TC02) | `.\bin\p6.exe data/full S002 2026-08-10` | Exactly 20.00% conversion, 80.00% target and three stockouts; **No alerts** | 45 s |
| 3. Empty dataset (TC05) | `.\bin\p6.exe data/edge/empty` | `Error: No valid records found.`; expected exit code **1** | 30 s |

Optional, if time permits:

```powershell
.\bin\p6.exe data/full S001 2026-08-04
```

This shows two HIGH alerts in stable order: Inventory Issue before Low Conversion. Allow the remaining time for transitions or questions.

## 3. Suggested narration

**Normal:** “We select store S001 on August 21. The program calculates the KPIs, identifies three alerts, and suggests three actions. Notice that these actions are still PENDING. The trend and summary show the store's performance across available dates.”

**Boundary:** “At exactly 20% conversion and 80% target achievement, with three stockouts, the program produces no alerts. This verifies the strict threshold conditions.” Show the daily report and `No alerts` line only; do not read the 29-day trend aloud.

**Empty dataset:** “When there are no valid records, the program reports a clear error and exits with code one. This is expected error handling, not a crash.” Immediately run `$LASTEXITCODE` before any other executable.

## 4. Error handling and contingency

- **Full dataset warnings:** Invalid CSV rows 91 and 92 generate warnings; other valid records are still processed. Warnings may appear before or after report output because stdout and stderr are separate streams.
- **Long output:** `data/full` prints a 29-day trend for S002. Show the daily report and `No alerts` line; scroll past the trend or use the terminal search. Do not read the entire table. Allocate 45 seconds maximum to TC02.
- **Check empty-data exit code:** Immediately after running TC05, enter `$LASTEXITCODE` in PowerShell; it should be `1`. Do this before another executable runs.
- **Wrong directory:** Run `Get-Location` and `Get-ChildItem data -Recurse -Filter daily_store.csv` to confirm the repository and datasets.
- **Compiler unavailable:** Check `g++ --version`. Do not claim a successful live build if compilation fails.
- **Time is short:** Prioritize TC01 and TC05, and verbally summarize TC02 with the slide evidence.

## 5. Slide accuracy note

Slides 5 and 6 contain **selected excerpts** from observed console output, not complete verbatim transcripts. Slide 6 omits the `Stockout` trend column and abbreviates the summary for readability. Refer to the terminal run or `tests/actual/` for full evidence. Slide 3 describes the logical workflow and names representative C++ functions; it is not a separate-module diagram.

## 6. Evidence and submission checklist

The 8 mandatory T18 cases (TC01, TC02, TC03, TC04a, TC04b, TC05, TC06, TC07) are documented as **8 PASS / 0 FAIL** using *functional verification*, not byte-for-byte matching. The recorded results and raw stdout/stderr are in `tests/test_cases.md` and `tests/actual/` on the T18 branch; ensure PR #34 is merged before claiming they are present on `main`.

For FINAL submission, confirm that `docs/slides.pdf` exists on `main`, all required files are included, relevant PRs have been reviewed and merged, and the team leader creates the `final` tag on `main`. The instructor's updated deadline, as communicated by the team, is **08 December 2026 at 23:59**; retain the instructor's announcement because the older brief still displays 09 December.

**Scope:** T19 provides presentation/demo documentation. It does not modify production C++ code or independently establish that the FINAL submission has been accepted.
