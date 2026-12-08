# T19 — Live Demo Plan (FINAL)

**Project:** SmartRetail P6 — Store Intelligence & Alert Engine  
**Group:** 06  
**Branch:** `feature/final-t19-presentation`  
**Environment:** Windows PowerShell, C++17 (`g++`)

## 1. Preparation

Open the **GitHub-linked repository** in VS Code (not the separate `M2 Group Project` draft folder):

```text
D:\my file\my document\College\Subjects\Fundamentals of Programming\smartretail-p6-group06
```

In the repository root:

```powershell
New-Item -ItemType Directory -Force bin | Out-Null
g++ -std=c++17 -Wall -Wextra -Wpedantic src/main.cpp -o bin/p6.exe
if ($LASTEXITCODE -ne 0) { throw "Build failed" }
Write-Host "BUILD SUCCESS"
```

Do not proceed with an old executable if compilation fails. Verify the latest integrated `src/main.cpp` before the presentation.

## 2. Three live scenarios (about 3 minutes)

| Order | Command | Evidence to point out | Time |
| --- | --- | --- | --- |
| 1. TC01 normal | `.\bin\p6.exe data/sample S001 2026-08-21` | Conversion 15.00%, target 71.00%, five stockouts, HIGH Inventory, HIGH Low Conversion, MEDIUM Sales Below Target; 3 PENDING actions; TREND and SUMMARY | 90 s |
| 2. TC02 exact boundary | `.\bin\p6.exe data/full S002 2026-08-10` | 20.00% conversion, 80.00% target, 3 stockouts; no alerts | 45 s |
| 3. TC05 empty data | `.\bin\p6.exe data/edge/empty` | `Error: No valid records found.` and exit code 1 | 30 s |

**Timing note:** The three scenarios take approximately 2 minutes and 45 seconds, leaving 15 seconds for transitions. Open the terminal and prepare the commands before starting the live demo.

Immediately after the empty-data command, run:

```powershell
$LASTEXITCODE
```

Expected value: `1`. Avoid running another executable before this check.

**Optional sorting demonstration:**

```powershell
.\bin\p6.exe data/full S001 2026-08-04
```

Point out the order of two HIGH alerts (Inventory Issue before Low Conversion). The observable order supports the demo; verify the sorting code separately before claiming a specific algorithm is implemented.

## 3. Presenting the 10 slides

- **Slide 2:** Explain explicitly: no automatic approval and no calculation of replenishment quantity.
- **Slide 3:** Use the condensed decision flowchart. Mention that the detailed T22 flowchart is in `docs/flowcharts/`.
- **Slide 4:** Show the simplified `main()` call graph and the principal structs; verify names against the latest source.
- **Slide 5:** Explain the stable sorting property and its equal-severity example; confirm implementation before submission.
- **Slide 6:** Show the selected daily report, TREND and SUMMARY excerpts.
- **Slide 7:** Explain sample/full/edge datasets, invalid-row warnings, zero visitors and missing dates.
- **Slide 8:** Explain 8 PASS / 0 FAIL and execute the three commands above.
- **Slide 9:** State the current limitations and realistic extensions.
- **Slide 10:** Cover team responsibilities and AI declaration.

## 4. Contingency and evidence

- Invalid rows 91 and 92 of the full dataset may produce warnings while valid rows continue; stdout/stderr can interleave.
- The full dataset can print a long TREND. Focus on the report and `No alerts` instead of reading the full table.
- Check `Get-Location` if paths fail; run `Get-ChildItem data -Recurse -Filter daily_store.csv` to confirm datasets.
- **If time runs short, retain the live `data/full` demonstration.** Shorten or omit the sample and empty-data demonstrations instead. Recorded evidence does not replace the required live `data/full` demo, except in the instructor-permitted machine-failure contingency.
- Source evidence: `tests/test_cases.md` and `tests/actual/` (16 stdout/stderr files for eight cases). These results represent **functional** comparison, not byte-for-byte matching.
- Slides contain abbreviated excerpts. Use the console or recorded evidence for full output.

## 5. PR #35 / FINAL submission checks

- Ensure `docs/slides.pptx`, `docs/slides.pdf`, `docs/presentation_script.md`, and `docs/live_demo_plan.md` are updated **together** in PR #35.
- Confirm `docs/slides.pdf` has **exactly 10 pages**.
- Confirm slide 3 accurately condenses the T22 overall program flow; the full flowchart is a separate documentation artifact.
- **Verify slide 4’s function/struct names and slide 5’s bubble-sort explanation against the latest `src/main.cpp`** before reviewer approval. The T22 image alone does not prove the sort algorithm.
- After approval, merge PR #35 so the PDF is on `main`. Coordinate with the group leader to ensure the `final` tag points to the finished `main` commit by the instructor's updated deadline of **08 December 2026, 23:59**.

## T22 Slide 3 presenter cue

Explain the main success and failure paths of the T22 flowchart.

The program validates command-line arguments, loads CSV records, filters the selected store, sorts records by date, and finds the requested day.

Invalid arguments, failed data loading, missing store data, missing dates, or failed report/trend generation lead to `return 1`.

If the daily report and TREND are generated successfully, the program calculates and prints SUMMARY, then finishes with `return 0`.

Optional store and date arguments use default values when omitted.
