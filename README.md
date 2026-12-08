# SmartRetail P6 - Store Intelligence & Alert Engine
## Team members and instructor

- Course: Fundamentals of Programming (C++)
- Project: P6 - Store Intelligence & Alert Engine
- Group: 06

| Member | GitHub username | Main responsibility |
| --- | --- | --- |
| Lưu Thị Ly Ly | Dynamightyy | Team leader; data input and validation |
| Trương Phạm Thu Hoài | Hoaitruong-29 | KPI and date processing; core flowchart; README |
| Đỗ Bích Thủy | boa-pooper | Alert generation, severity sorting and proposed actions |
| Nguyễn Thanh Thảo | toni1i | Trend, summary and report formatting |

Instructor: Lê Văn Thể
Instructor's GitHub account: [@vvvanthe](https://github.com/vvvanthe)

## Problem specification

This C++17 console program reads daily store metrics, calculates KPIs,
compares the selected day with the previous available day, generates
alerts and proposes actions for a manager to review.

The following sections specify the required final program behaviour.

Implementation status reviewed on 2026-12-06 against `main` commit
`a64b87c9399c616e51f147d24d8a69d45b148526`:

- The shared T04-T11 modules and the T12-T14 reporting module are merged;
  the reporting implementation and its documentation were merged in
  [PR #17](https://github.com/Dynamightyy/smartretail-p6-group06/pull/17).
- The module integration tests were merged in
  [PR #30](https://github.com/Dynamightyy/smartretail-p6-group06/pull/30).
  They support T18 and do not replace the mandatory system tests.
- The mandatory TC01-TC07 definitions and expected outputs, including
  TC04a/TC04b, were merged in
  [PR #31](https://github.com/Dynamightyy/smartretail-p6-group06/pull/31).
  The mandatory TC01-TC07 system tests have been executed, and their
  Actual/Status results are documented in
  [PR #34](https://github.com/Dynamightyy/smartretail-p6-group06/pull/34)
  (pending review/merge).
- T15 command-line integration was merged in
  [PR #33](https://github.com/Dynamightyy/smartretail-p6-group06/pull/33).
  The integrated program has been exercised against sample, full,
  and edge datasets in PR #34. Final submission verification remains pending.

- [PR #32](https://github.com/Dynamightyy/smartretail-p6-group06/pull/32)
  updates T22's core/T11 documentation and local evidence; it is currently
  open. The overall flowchart still needs final alignment with T15.

The run commands below describe the required final CLI. Verify them on the
integrated `main` before recording complete system-test or final readiness.

### Input

The program reads one CSV file:

`<data_folder>/daily_store.csv`

Required header:

```csv
date,store_id,visitors,orders,revenue,target_revenue,stockout_products
```

- `date`: a valid date in YYYY-MM-DD format.
- `store_id`: the store identifier.
- `visitors`, `orders`, `stockout_products`: non-negative integers.
- `revenue`, `target_revenue`: integer amounts in VND.
- `target_revenue` must be greater than zero.

Command-line format:

```text
p6 <data_folder> [store_id] [date]
```

The default store is `S001`. If no date is supplied, the program uses
the latest available date for the selected store.

### Processing

1. Read CSV records into a vector of structs.
2. Validate each record. Skip invalid rows and print a warning to
   standard error (`cerr`) with the line number.
3. Select the requested store and date.
4. Calculate the KPIs:
   - Conversion rate = orders / visitors × 100%.
   - Target achievement = revenue / target_revenue × 100%.
   - If visitors = 0, conversion is `n/a`; do not divide by zero.
5. Find the most recent earlier date with data for the same store.
   Compare the KPIs using percentage-point changes.
6. Check all three alert rules independently, in the order below.

| Order | Condition | Severity | Alert | Proposed action |
| --- | --- | --- | --- | --- |
| 1 | stockout_products > 3 | HIGH | Inventory Issue | Check and restock shelves |
| 2 | Valid conversion rate < 20% | HIGH | Low Conversion | Review customer engagement |
| 3 | Target achievement < 80% | MEDIUM | Sales Below Target | Add staff support |

7. Sort alerts using a manually implemented stable bubble sort:
   HIGH before MEDIUM; equal-severity alerts retain their rule order.
8. Create one proposed action per alert, initially marked `PENDING`.
9. Calculate the trend and summary for all available dates of the
   selected store.

If a file is missing, the dataset is empty, or the requested store/date
has no data, display a clear error without crashing.

### Output

The program prints:

- A daily report containing store/date, visitors, orders, conversion rate,
  revenue, target achievement and stockouts, in the sample's field order.
- A comparison with the previous available date, if one exists.
- Alerts in the required severity and rule order.
- Recommended actions and their `PENDING` approval status.
- A TREND table for all available dates of the selected store,
  including conversion, target achievement, stockouts and alert codes.
- A SUMMARY containing:
  - Number of days with at least one HIGH alert out of all available days.
  - Date with the lowest valid conversion rate, excluding `n/a` days.
  - Longest sequence of available dates where every date has an alert;
    report its length, start date and end date. On a tie, use the
    earliest sequence.

Rates are displayed using `fixed` and `setprecision(2)`.

## Build and run

Prerequisite: a compiler supporting C++17, such as g++.


Run the following commands from the repository root.
The integrated T15 command-line interface supports a dataset folder,
an optional store ID, and an optional date.



### macOS, Linux or Git Bash

```bash
mkdir -p bin
g++ -std=c++17 -Wall -Wextra src/main.cpp -o bin/p6

# Sample case from the project brief
./bin/p6 data/sample S001 2026-08-21

# Use the default store and its latest available date
./bin/p6 data/sample

# Other lecturer-provided datasets
./bin/p6 data/full
./bin/p6 data/edge/empty
./bin/p6 data/edge/dirty
```

### Windows PowerShell

```powershell
New-Item -ItemType Directory -Force bin | Out-Null
g++ -std=c++17 -Wall -Wextra src/main.cpp -o bin/p6.exe

.\bin\p6.exe data/sample S001 2026-08-21
.\bin\p6.exe data/sample
.\bin\p6.exe data/full
.\bin\p6.exe data/edge/empty
.\bin\p6.exe data/edge/dirty
```

The executable is generated locally in `bin/` and is not committed
to the repository.

## Assumptions and limitations

- The CSV file has a header on its first line; fields contain no commas.
- Store records may be interleaved, and dates may have gaps.
- Valid dates use YYYY-MM-DD format and can be compared as strings.
- Revenue values are stored using `long long`; ratios use floating-point
  calculations.
- A day with zero visitors is valid, but its conversion rate is `n/a`.
  It does not trigger Low Conversion and is excluded from the search
  for the lowest conversion.
- A row with zero target revenue is invalid and must be skipped with
  a warning.
- The previous day means the previous available date for the same store,
  rather than necessarily the previous calendar date.
- Alert streaks count consecutive available records in date order;
  a missing calendar date does not by itself break a streak.
- Lecturer-provided input datasets are kept unchanged.

## Project boundaries

- The mandatory program proposes actions with status `PENDING`.
  It never automatically marks an action as `APPROVED`.
- The program does not calculate replenishment or order quantities.
- P6 reads `daily_store.csv`; it does not use the CSV files belonging
  to the other SmartRetail projects.
- The implementation follows the required course techniques:
  functions, structs, vectors, strings, file input, manually written
  searching/sorting algorithms and at least one recursive function.
- Alert sorting uses stable bubble sort, not `std::sort`.

## References

- Lecturer-provided Project Brief P6:
  Store Intelligence & Alert Engine, especially sections 3-7.
- Lecturer-provided submission guide, especially section 6:
  required README contents.
- Lecturer-provided GitHub workflow guide.

## Task assignment table

The table records implementation and supporting-documentation responsibilities.
All production C++ functions and structs are kept in `src/main.cpp`.
Core function: `evaluateDay()` - T10 - Bích Thủy.

PR links identify submitted work. A linked PR that is still open does not
establish task completion. T15 integration has been merged in PR #33. Mandatory system-test
execution is documented in PR #34 (pending review/merge).
Final submission verification remains pending.

| ID | Task | Function / file | Assignee | Reviewer | Flowchart | PR |
| --- | --- | --- | --- | --- | --- | --- |
| T01 | Set up public repository, invite collaborators and protect main | GitHub repository settings | Ly Ly | N/A | Not needed | N/A |
| T02 | Create repository skeleton, PR template and copy lecturer data | `.gitignore`, `.github/pull_request_template.md`, `src/`, `data/`, `tests/`, `docs/` | Ly Ly | Thu Hoài | Not needed | [#7](https://github.com/Dynamightyy/smartretail-p6-group06/pull/7) (scaffold), [#9](https://github.com/Dynamightyy/smartretail-p6-group06/pull/9) (CSV data) |
| T03 | Create task assignment table | `README.md` | Thu Hoài | Ly Ly | Not needed | [#7](https://github.com/Dynamightyy/smartretail-p6-group06/pull/7) |
| T04 | Define shared structs and read daily_store.csv into a vector | Shared structs, `loadDailyStore()` | Ly Ly | Thu Hoài | [Flowchart and pseudocode](docs/flowcharts/T04-T05-data-input-validation.md) | [#9](https://github.com/Dynamightyy/smartretail-p6-group06/pull/9), [#20](https://github.com/Dynamightyy/smartretail-p6-group06/pull/20), [#24](https://github.com/Dynamightyy/smartretail-p6-group06/pull/24) |
| T05 | Validate CSV records, skip invalid rows and print warnings with line numbers | `isValidDate()`, `loadDailyStore()` | Ly Ly | Thanh Thảo | [Flowchart and pseudocode](docs/flowcharts/T04-T05-data-input-validation.md) | [#9](https://github.com/Dynamightyy/smartretail-p6-group06/pull/9), [#20](https://github.com/Dynamightyy/smartretail-p6-group06/pull/20), [#24](https://github.com/Dynamightyy/smartretail-p6-group06/pull/24) |
| T06 | Calculate conversion and target achievement; handle zero denominators | `calculateKPI()` | Thu Hoài | Bích Thủy | [Flowchart and pseudocode](docs/flowcharts/T06-kpi.md) | [#12](https://github.com/Dynamightyy/smartretail-p6-group06/pull/12), [#23](https://github.com/Dynamightyy/smartretail-p6-group06/pull/23) |
| T07 | Filter store records, sort dates, recursively find the selected date and locate the previous available date | `filterStoreDays()`, `sortDaysByDate()`, `findDay()`, `previousDay()` | Thu Hoài | Ly Ly | [Flowchart and pseudocode](docs/flowcharts/T07-date-processing.md) | [#22](https://github.com/Dynamightyy/smartretail-p6-group06/pull/22) |
| T08 | Compare the selected day with the previous available day | `DayComparison`, `compareDays()` | Thu Hoài | Thanh Thảo | [Flowchart and pseudocode](docs/flowcharts/T08-compare-days.md) | [#26](https://github.com/Dynamightyy/smartretail-p6-group06/pull/26) |
| T09 | Check inventory, conversion and target alert rules | `checkInventory()`, `checkConversion()`, `checkTarget()` | Bích Thủy | Thu Hoài | [Flowchart and pseudocode](docs/flowcharts/T09-alert-rules.md) | [#18](https://github.com/Dynamightyy/smartretail-p6-group06/pull/18) |
| T10 | CORE: generate daily alerts and sort by severity using stable bubble sort | `evaluateDay()`, `sortAlerts()` | Bích Thủy | Ly Ly | [Flowchart and pseudocode](docs/flowcharts/T10-evaluate-day.md) | [#19](https://github.com/Dynamightyy/smartretail-p6-group06/pull/19) |
| T11 | Create one proposed action per alert with PENDING status | `createProposedActions()` | Bích Thủy | Thanh Thảo | [Flowchart and pseudocode](docs/flowcharts/T11-proposed-actions.md) | [#27](https://github.com/Dynamightyy/smartretail-p6-group06/pull/27), [#29](https://github.com/Dynamightyy/smartretail-p6-group06/pull/29) |
| T12 | Print the daily KPI report, alerts and proposed actions | `printReport()` | Thanh Thảo | Thu Hoài | [Flowchart and pseudocode](docs/flowcharts/T12-daily-kpi-report.md) | [#17](https://github.com/Dynamightyy/smartretail-p6-group06/pull/17) (merged) |
| T13 | Print the TREND table for every available day of the selected store | `printTrend()` | Thanh Thảo | Bích Thủy | [Flowchart and pseudocode](docs/flowcharts/T13-trend-report.md) | [#17](https://github.com/Dynamightyy/smartretail-p6-group06/pull/17) (merged) |
| T14 | Calculate and print HIGH-alert days, lowest conversion and longest alert streak | `calculateSummary()`, `printSummary()` | Thanh Thảo | Ly Ly | [Flowchart and pseudocode](docs/flowcharts/T14-summary-report.md) | [#17](https://github.com/Dynamightyy/smartretail-p6-group06/pull/17) (merged) |
| T15 | Handle command-line arguments, defaults, errors and the overall program flow | `main()` | Ly Ly | Thu Hoài | [Flowchart and pseudocode](docs/flowcharts/T15-main-integration.md) | [#33](https://github.com/Dynamightyy/smartretail-p6-group06/pull/33) |
| T16 | Document overall flow, function relationships, structs, input/output and algorithms | `docs/architecture.md` | Ly Ly | Thanh Thảo | Not needed | [#21](https://github.com/Dynamightyy/smartretail-p6-group06/pull/21) |
| T17 | Write TC01–TC07 and their expected outputs | `tests/test_cases.md`, `tests/expected/` | Bích Thủy | Thu Hoài | Not needed | [#31](https://github.com/Dynamightyy/smartretail-p6-group06/pull/31) (merged; expected results) |
| T18 | Run tests on sample, full and edge data; record actual results and Pass/Fail | `tests/test_cases.md`, `tests/actual/` | Thanh Thảo | Bích Thủy | Not needed | [#30](https://github.com/Dynamightyy/smartretail-p6-group06/pull/30) (merged; module checks), [#34](https://github.com/Dynamightyy/smartretail-p6-group06/pull/34) (system tests completed; pending review/merge) |
| T19 | Prepare presentation slides and the live demo plan | `docs/slides.pdf` | Thanh Thảo | Bích Thủy | Not needed | Pending |
| T20 | Complete README specification, build/run instructions, assumptions, references and AI declaration | `README.md` | Thu Hoài | Ly Ly | Not needed | [#8](https://github.com/Dynamightyy/smartretail-p6-group06/pull/8), [#28](https://github.com/Dynamightyy/smartretail-p6-group06/pull/28) |
| T21 | Check the final submission and push the final tag | Git tag `final` on `main` | Ly Ly | N/A | Not needed | N/A |
| T22 | Draw the overall project flowchart and document core alert flowcharts/pseudocode | [Overall flow](docs/flowcharts/T22-main-flow.md), [Core alerts](docs/flowcharts/T22-core-alerts.md) | Thu Hoài | Ly Ly | Required | [#13](https://github.com/Dynamightyy/smartretail-p6-group06/pull/13), [#32](https://github.com/Dynamightyy/smartretail-p6-group06/pull/32) (open; core/T11 update); overall final alignment pending T15 |

Notes:

- T02's scaffold was introduced by Ly Ly's commit
  [9a3e3af](https://github.com/Dynamightyy/smartretail-p6-group06/commit/9a3e3af2d1e2100d8f422346b97db8aa357fda93),
  included in PR #7. The actual CSV datasets were added in PR #9.
- `Required` means a flowchart and pseudocode must accompany the code task;
  it does not mean those documents are already complete.
- Each code task must include `docs/flowcharts/Txx-task-name.md`,
  containing its flowchart image and pseudocode.
- `Pending` must be replaced with the actual PR number or link.
- `N/A` identifies repository settings or tagging work that does not use a PR.
- Reviewers must be different from assignees.
- Each member must author at least two merged code PRs and one merged
  non-code PR, and review at least two PRs from other members.

## AI declaration

ChatGPT assisted with organizing the task assignment table,
drafting README content, and drafting the T06 KPI code, flowchart
and pseudocode. T06 was checked locally using the sample dataset
and two edge cases: zero visitors and positive visitors with zero
orders. The team is responsible for reviewing and understanding
the submitted code and documentation.
ChatGPT assisted with explanations and reference drafts for the T07
functions, flowcharts, pseudocode and tests. Thu Hoai remains responsible
for reviewing, understanding and verifying the submitted work.
ChatGPT assisted with the T08 design, implementation draft, flowchart,
pseudocode and tests. Thu Hoai is responsible for reviewing,
understanding and verifying the submitted work.
ChatGPT assisted with the T12-T14 refactoring draft, flowcharts,
pseudocode and tests. Thu Hoai assisted Thanh Thao with the
integration review.
Claude (Anthropic) assisted Thanh Thao with the T12-T14 output-format
fixes (section 6 layout, bool returns, ostream parameter), the
report tests and the matching pseudocode updates. Thanh Thao is
responsible for reviewing, understanding and verifying this work.

ChatGPT assisted Thu Hoai with checking README requirements and drafting
the T20 updates, and with drafting/revising the T22 overall/core flowcharts,
pseudocode and verification documentation.
T15 CLI integration was subsequently merged in PR #33, and mandatory
system-test execution is documented in PR #34 (pending review/merge).


As declared in Ly Ly's PRs #9, #20, #21 and #24, ChatGPT assisted with CSV
parsing/validation guidance, test/Git workflow guidance, and the T04-T05/T16
flowchart, pseudocode and architecture documentation. Ly Ly remains
responsible for her implementation and verification.

As declared in Bich Thuy's PRs #18, #19 and #27, Gemini assisted with
drafting the T09 rule checks, T10 alert collection/stable bubble sort,
T11 proposed-action generation, their flowcharts/pseudocode and the T11
unit tests. Bich Thuy remains responsible for reviewing and verifying
these contributions.

For Thanh Thao's PR #30, ChatGPT assisted with the initial integration-test
implementation, review and documentation. Claude (Anthropic) assisted with
the previous-day comparison, real full/edge dataset cases and documentation
revisions. Thanh Thao remains responsible for verifying the submitted tests.

For Thanh Thao's T18 (PR #34), ChatGPT (OpenAI) assisted with
PowerShell build and test commands, separate stdout/stderr capture,
functional verification of TC01-TC07, documentation of Actual/Status
results, and preparation of the PR description. Thanh Thao executed
the tests locally, inspected the actual outputs, and remains
responsible for the submitted results.

This declaration records the assistance disclosed for the named tasks.

AI-assisted drafts and checks do not replace each contributor's own
understanding, verification, or responsibility for the final submission.


For Ly Ly's T15 (PR #33), ChatGPT (OpenAI) assisted with
command-line argument handling, module integration, error handling,
testing guidance, code review, flowchart and pseudocode drafting.