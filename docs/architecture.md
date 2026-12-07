# SmartRetail P6 — Software Architecture (T16)

**Project:** Store Intelligence & Alert Engine — Group 06
**Owner:** Luu Thi Ly Ly
**Reviewer:** Nguyen Thanh Thao
**Implementation reference:** [T15 / PR #33](https://github.com/Dynamightyy/smartretail-p6-group06/pull/33), merged `main` commit [`d6255f3`](https://github.com/Dynamightyy/smartretail-p6-group06/commit/d6255f3c7a3d1c09d3bb255d435cc6f1d762f62c).
**Source:** [`src/main.cpp`](../src/main.cpp)

## 1. Overall Program Flow

### 1.1 Objective

SmartRetail P6 is a C++17 console program that reads daily store metrics, validates records, computes KPIs, compares a selected date with the previous available date of the same store, generates ordered alerts and proposes actions for manager review. It also prints the selected store's historical trend and summary.

All required production functions and structs are integrated into `src/main.cpp`. The `UNIT_TEST` guard allows test drivers to reuse the implementation without compiling the production entry point twice.

### 1.2 Overall flowchart

The following integrated T15 flowchart describes the production entry point, including the argument, input-file and report failure branches.

![Integrated program flow](flowcharts/T15-main-integration.drawio.png)

- [T15 flowchart and pseudocode](flowcharts/T15-main-integration.md)
- [Editable T15 diagram](flowcharts/T15-main-integration.drawio)
- [T22 overall design and documentation](flowcharts/T22-main-flow.md) — maintained separately by the T22 owner; verify its final alignment with T15 before submission.

### 1.3 Execution sequence

1. Validate the argument count and build the path `<data_folder>/daily_store.csv`.
2. Use the supplied store ID or default to `S001`; retain the requested date if provided.
3. Call `loadDailyStore()` to read and validate the CSV. Stop if loading fails or no valid records remain.
4. Call `filterStoreDays()` for the selected store. Stop if the result is empty.
5. Call `sortDaysByDate()` to order available records chronologically.
6. If no date was supplied, select the last available date in the sorted vector.
7. Call recursive `findDay()` to locate the requested date. Stop if it is unavailable.
8. Call `printReport()` to print the selected day's KPIs, comparison, alerts and PENDING actions. Stop if it returns false.
9. Call `printTrend()` to print the store's available dates. Stop if it returns false.
10. Call `calculateSummary()` and then `printSummary()`.
11. Return `0` on success; the failure paths return `1`.

### 1.4 Error handling

| Condition | Actual behavior |
| --- | --- |
| Invalid argument count | Print CLI usage to `cerr`; return 1. |
| Missing/unreadable CSV, unreadable header or invalid header | Loader prints an error and returns false; main returns 1. |
| Invalid CSV row | Print a warning with its line number to `cerr`; skip that row and continue. |
| No valid records | Print `Error: No valid records found.`; return 1. |
| Requested store absent | Print a store-specific error; return 1. |
| Requested date absent | Print a date/store-specific error; return 1. |
| Daily report or trend returns false | Stop after the corresponding error; return 1. |
| No previous available date | Continue reporting; display `none (first day with data)`. |
| Zero visitors | Valid record; conversion is `n/a`. |

## 2. Core Function: Daily Alert Generation

### 2.1 Core flowchart

The core function is `evaluateDay(const DayRecord& d)` (T10, Bich Thuy). It receives a validated daily record and returns a `vector<Alert>` sorted in descending severity while retaining rule order for equal severities.

![Core evaluateDay flowchart](flowcharts/T22-evaluate-day.png.drawio.png)

[Detailed core flowcharts and pseudocode](flowcharts/T22-core-alerts.md) | [T10 task documentation](flowcharts/T10-evaluate-day.md)

### 2.2 Alert rules

| Rule order | Condition | Severity | Alert | Proposed action |
| --- | --- | --- | --- | --- |
| 1 | `stockouts > 3` | HIGH (3) | Inventory Issue | Check and restock shelves |
| 2 | `visitors > 0` and conversion rate below 20% | HIGH (3) | Low Conversion | Review customer engagement |
| 3 | Target achievement below 80% (valid positive target) | MEDIUM (2) | Sales Below Target | Add staff support |

All three rules are evaluated independently. Equality at any threshold does not trigger that rule. A zero-visitor record skips the conversion rule but still undergoes inventory and target checks.

The helper guards below reproduce the exact comparisons in `src/main.cpp`. A guard returning false means that the corresponding alert is not generated.

| Helper | Return false when | Otherwise |
| --- | --- | --- |
| `checkInventory()` | `d.stockouts <= 3` | Write the HIGH Inventory Issue alert through the reference parameter and return true. |
| `checkConversion()` | `d.visitors <= 0`; otherwise compute conversion and return false when conversion is `>= 20.0`. | Write the HIGH Low Conversion alert and return true. |
| `checkTarget()` | `d.target_revenue <= 0`; otherwise compute target achievement and return false when it is `>= 80.0`. | Write the MEDIUM Sales Below Target alert and return true. |

The conversion and target helpers actually divide after casting the numerator to `double`, then multiply by `100.0`. The non-positive-denominator guards prevent division by zero.

### 2.3 Core pseudocode

```text
FUNCTION evaluateDay(d) RETURNS vector<Alert>
    alerts <- empty vector<Alert>
    DECLARE temporary Alert

    IF checkInventory(d, temporary) THEN
        APPEND a copy of temporary TO alerts
    END IF

    IF checkConversion(d, temporary) THEN
        APPEND a copy of temporary TO alerts
    END IF

    IF checkTarget(d, temporary) THEN
        APPEND a copy of temporary TO alerts
    END IF

    CALL sortAlerts(alerts)
    RETURN alerts
END FUNCTION
```

### 2.4 Stable sorting and manager review

![Stable alert sorting flowchart](flowcharts/T22-sort-alerts.png.drawio.png)

`sortAlerts()` implements bubble sort. It swaps adjacent elements only when the left severity is strictly lower than the right severity, and stops early if a pass makes no swaps. Equal-severity alerts are never swapped with one another.

`createProposedActions()` (T11) creates one `ProposedAction` for each ordered alert and sets its initial status to `PENDING`. The `Alert` struct itself has no approval-status field. `printReport()` prints the actions and counts those whose status is `PENDING`. No automatic approval occurs.

## 3. Function Relationships and Data Structures

### 3.1 Integrated call tree

The tree below represents direct calls between project-defined functions in the integrated production source. The direct children of `main()` follow execution order. Within each function, repeated calls to the same helper are collapsed and shown at their first call position; conditional calls occur only when the corresponding branch is taken. Standard-library calls are omitted.

```text
main()
|-- loadDailyStore()
|   `-- isValidDate()
|-- filterStoreDays()
|-- sortDaysByDate()
|-- findDay()
|   `-- findDay() [recursive]
|-- printReport()
|   |-- filterStoreDays()
|   |-- sortDaysByDate()
|   |-- findDay() [recursive as above]
|   |-- compareDays()
|   |   |-- calculateKPI()
|   |   `-- previousDay()
|   |-- evaluateDay()
|   |   |-- checkInventory()
|   |   |-- checkConversion()
|   |   |-- checkTarget()
|   |   `-- sortAlerts()
|   |-- createProposedActions()
|   |-- formatRate()
|   `-- formatChange()
|       `-- formatRate()
|-- printTrend()
|   |-- filterStoreDays()
|   |-- sortDaysByDate()
|   |-- calculateKPI()
|   |-- evaluateDay() [same core calls as above]
|   `-- formatRate()
|-- calculateSummary()
|   |-- filterStoreDays()
|   |-- sortDaysByDate()
|   |-- calculateKPI()
|   `-- evaluateDay() [same core calls as above]
`-- printSummary()
    `-- formatRate()
```

`main()` selects and validates the requested store/date before invoking the report functions. `printReport()`, `printTrend()` and `calculateSummary()` each filter and sort the original records independently using shared helpers; `printSummary()` only formats the supplied summary. The alert rules compute their condition directly from the validated record; they do not call `calculateKPI()` internally.

### 3.2 Shared data structures

| Struct | Fields and types | Purpose |
| --- | --- | --- |
| `DayRecord` | `date`, `store_id`: string; `visitors`, `orders`, `stockouts`: int; `revenue`, `target_revenue`: long long | One validated CSV row. |
| `KPIResult` | `conversion`, `targetAchievement`: double; `conversionValid`: bool | Rates and conversion availability. |
| `Alert` | `severity`: int; `type`, `detail`, `action`: string | Generated alert and its suggested action. |
| `ProposedAction` | `severity`: int; `type`, `detail`, `action`, `status`: string | One recommendation with initial PENDING status. |
| `DayComparison` | `currentFound`, `hasPrevious`, `conversionChangeValid`: bool; `currentDate`, `previousDate`: string; `currentKPI`, `previousKPI`: KPIResult; `currentStockouts`, `previousStockouts`: int; `conversionChangePts`, `targetChangePts`: double | Current and previous available day, with valid percentage-point changes. |
| `StoreSummary` | `highAlertDays`, `totalDays`, `longestAlertStreak`: int; `hasValidConversion`: bool; `lowestConversion`: double; `lowestConversionDate`, `streakStartDate`, `streakEndDate`: string | Aggregated results over the selected store's available records. |

**Data flow:** CSV rows → `vector<DayRecord>` → selected store's sorted records → `KPIResult` / `DayComparison` / `vector<Alert>` → `vector<ProposedAction>` → console report. Historical records also feed the TREND output and `StoreSummary`.

### 3.3 Module ownership and traceability

| Task | Owner | Responsibility | Documentation / implementation |
| --- | --- | --- | --- |
| T04–T05 | Ly Ly | CSV loading and validation | [Task documentation](flowcharts/T04-T05-data-input-validation.md), [#9](https://github.com/Dynamightyy/smartretail-p6-group06/pull/9) |
| T06 | Thu Hoai | KPI calculation | [T06](flowcharts/T06-kpi.md), [#12](https://github.com/Dynamightyy/smartretail-p6-group06/pull/12) |
| T07 | Thu Hoai | Filtering, sorting and recursive date search | [T07](flowcharts/T07-date-processing.md), [#22](https://github.com/Dynamightyy/smartretail-p6-group06/pull/22) |
| T08 | Thu Hoai | Previous available day comparison | [T08](flowcharts/T08-compare-days.md), [#26](https://github.com/Dynamightyy/smartretail-p6-group06/pull/26) |
| T09 | Bich Thuy | Individual alert rules | [T09](flowcharts/T09-alert-rules.md), [#18](https://github.com/Dynamightyy/smartretail-p6-group06/pull/18) |
| T10 | Bich Thuy | Core alert generation and stable severity sorting | [T10](flowcharts/T10-evaluate-day.md), [#19](https://github.com/Dynamightyy/smartretail-p6-group06/pull/19) |
| T11 | Bich Thuy | Proposed actions | [T11](flowcharts/T11-proposed-actions.md), [#27](https://github.com/Dynamightyy/smartretail-p6-group06/pull/27) |
| T12–T14 | Thanh Thao | Daily report, trend and summary | [T12](flowcharts/T12-daily-kpi-report.md), [T13](flowcharts/T13-trend-report.md), [T14](flowcharts/T14-summary-report.md), [#17](https://github.com/Dynamightyy/smartretail-p6-group06/pull/17) |
| T15 | Ly Ly | Production entry point and CLI | [T15](flowcharts/T15-main-integration.md), [#33](https://github.com/Dynamightyy/smartretail-p6-group06/pull/33) |
| T22 | Thu Hoai | Overall and core diagrams | [Overall](flowcharts/T22-main-flow.md), [Core](flowcharts/T22-core-alerts.md), [#32](https://github.com/Dynamightyy/smartretail-p6-group06/pull/32) |

## 4. Input, Output and Project Boundaries

### 4.1 Input contract

The program reads `<data_folder>/daily_store.csv` with the exact header:

```csv
date,store_id,visitors,orders,revenue,target_revenue,stockout_products
```

| Field | Validation / representation |
| --- | --- |
| `date` | Valid `YYYY-MM-DD` calendar date, including leap-year checks. |
| `store_id` | Non-empty string. |
| `visitors`, `orders`, `stockout_products` | Non-negative integers; the last maps to `DayRecord.stockouts`. |
| `revenue` | Non-negative integer VND, represented by `long long`. |
| `target_revenue` | Strictly positive integer VND, represented by `long long`. |
| CSV record | Seven fields; fields are assumed not to contain commas. |

Datasets: `data/sample/`, `data/full/`, `data/edge/dirty/`, `data/edge/empty/`. Lecturer-provided data is not modified by the program. The loader assumes unquoted, comma-separated fields as specified in the brief; it does not detect duplicate store/date records. For an unambiguous selected-day lookup, the dataset should contain at most one valid record per store and date.

### 4.2 Command-line interface

```text
p6 <data_folder> [store_id] [date]
```

Default store: `S001`. Default date: the latest available date of the selected store, after chronological sorting. The path is relative to the current working directory unless an absolute folder path is provided.

Example (Windows PowerShell, repository root):

```powershell
New-Item -ItemType Directory -Force bin | Out-Null
g++ -std=c++17 -Wall -Wextra -Wpedantic src/main.cpp -o bin/p6.exe
.\bin\p6.exe data/sample S001 2026-08-21
```

### 4.3 Output contract

| Section | Output |
| --- | --- |
| DAILY STORE REPORT | Store/date, visitors, orders, conversion, revenue, target achievement, stockouts and previous-day comparison. |
| ALERTS | Applicable alert types and details, HIGH before MEDIUM, preserving rule order for equal severity. |
| RECOMMENDED ACTIONS | One action per alert, PENDING status and total pending count. |
| TREND | All available dates of the selected store in ascending order; conversion, target achievement, stockouts and severity codes (`H`, `M`, combinations such as `HHM`, or `-`). |
| SUMMARY | HIGH-alert days / total days, earliest date with lowest valid conversion, longest alert streak with length and start/end dates. |
| Diagnostics | Errors and invalid-row warnings on `cerr`; reports on `cout` in production. |

**Files written:** None. The mandatory production program writes its reports to standard output and diagnostics to standard error; it does not create or modify CSV files. Files under `tests/` and `docs/` are supporting artifacts, not production output.

Rates are displayed to two decimal places. Revenue is displayed in millions of VND to one decimal place. Changes in rates are expressed in percentage points, not relative percentages. The comparison is displayed before the ALERTS section.

### 4.4 What the project does NOT do

- No automatic approval, rejection or execution of recommended actions. Mandatory actions remain `PENDING` for manager review.
- No calculation of replenishment or order quantities.
- No processing of other SmartRetail projects' CSV files, no database or GUI.
- No mandatory export of reports or persistence of approval decisions. The optional decision extension is outside the current implementation.
- No user-defined classes, inheritance, dynamic allocation with `new`/`delete`, or pointer-based record processing. The only explicit pointer syntax in the production entry point is the standard CLI signature `char* argv[]`; project data is passed using values and references. The brief prohibits pointer-based solutions.
- No assumption that every calendar date exists in the dataset.

## 5. Algorithms, Searching, Sorting and Recursion

| Technique | Function | Rationale |
| --- | --- | --- |
| Sequential CSV reading | `loadDailyStore()` | Process and validate records one row at a time; preserve valid data when individual rows are invalid. |
| Calendar validation | `isValidDate()` | Fixed-width syntax, digit checks, month/day limits and leap-year rules. |
| Linear store filtering | `filterStoreDays()` | Select matching store records even when stores are interleaved. O(n) time. |
| Manual bubble sort | `sortDaysByDate()` | Sort valid fixed-width date strings chronologically; stable for equal dates, early exit when sorted. The manual algorithm is simple to trace and consistent with the course scope. O(m²) worst-case time. |
| Recursive binary search | `findDay()` | Search the sorted store vector by halving the index range rather than scanning each date; this also supplies the recursive function required by the brief. O(log m) time and recursive stack depth for nonempty vectors; empty search range returns -1. |
| Previous available record | `previousDay()` | Use the preceding index when valid; O(1). A missing calendar date does not prevent comparison. |
| KPI calculation | `calculateKPI()` | Conversion = 100 × orders / visitors when visitors > 0; target achievement = 100 × revenue / target revenue. |
| Stable bubble sort | `sortAlerts()` | Descending severity, strict comparison preserves rule order. The brief explicitly requires stable bubble sort; it is easy to trace and at most three alerts are generated per record. |
| Historical scan | `calculateSummary()` | After filtering/sorting, scan available records to count HIGH days, find minimum valid conversion and track longest alert streak. |

Here `n` is the total number of valid records and `m` is the number for the selected store. The historical scan itself is linear in `m`, excluding its filtering and sorting steps. The complete historical summary therefore also includes the O(n) filtering and O(m²) worst-case sorting costs. Both sorting functions are manually implemented; `std::sort` is not used.

### 5.1 Recursive search pseudocode

```text
FUNCTION findDay(days, date, left, right) RETURNS int
    IF left > right THEN
        RETURN -1
    END IF
    mid <- left + (right - left) DIV 2
    IF days[mid].date = date THEN
        RETURN mid
    END IF
    IF date < days[mid].date THEN
        RETURN findDay(days, date, left, mid - 1)
    END IF
    RETURN findDay(days, date, mid + 1, right)
END FUNCTION
```

### 5.2 Missing dates, zero conversion denominators and ties

- If 2026-08-18 is missing and the previous available record is 2026-08-17, the report for 2026-08-19 compares with 2026-08-17.
- A zero-visitor day has unavailable conversion (`n/a`). Conversion change is computed only if both conversion rates are valid. The day is excluded from the minimum conversion search.
- `calculateSummary()` counts a day with one or more HIGH alerts once, regardless of how many HIGH alerts that day contains.
- An alert streak counts consecutive available records with any alert. A record with no alerts resets the streak; a missing calendar date does not.
- The minimum conversion and longest streak are updated only on strict improvements, preserving the earliest result on ties in chronological order.

## 6. Verification and Final Submission

The production integration is merged in PR #33. This architecture describes the integrated source, not the earlier feature-branch prototypes.

- [Mandatory test matrix and Actual/Status](../tests/test_cases.md)
- [Expected outputs](../tests/expected/)
- [T15 execution evidence](images/T15/)
- [T18 system testing PR #34](https://github.com/Dynamightyy/smartretail-p6-group06/pull/34)

The sample baseline TC01 was checked following T15 integration. The official complete system-test records are maintained by T18; PR #34 was open at the time of preparing this revision. See the current test matrix for the authoritative merged results. This architecture document does not certify an independent rerun of all tests.

### Final verification checklist

- [x] Required T04–T15 production modules are integrated in `src/main.cpp` at the referenced checkpoint.
- [x] CLI, default selection, main error paths, shared structs and recursive search are documented against the integrated source.
- [ ] T22 overall diagram and README confirmed against the final implementation.
- [ ] T18 Actual/Status and execution evidence reviewed and merged.
- [ ] Final clean build and mandatory system-test regression completed.
- [ ] All documentation links and diagrams checked on GitHub.
- [ ] This T16 revision reviewed by another team member and merged.
- [ ] Final submission checklist completed and `final` tag pushed by the leader.

## 7. Sources, Traceability and AI Declaration

- Lecturer-provided SmartRetail P6 project brief, Sections 2–7: boundaries, input, functional rules, technical constraints, sample output and required tests.
- Lecturer-provided SmartRetail submission guide, Sections 2.2, 2.5–2.6, 3, 4 and 7: repository structure, task documentation, architecture, testing and final verification.
- [Team README](../README.md) and task assignment table.
- [Integrated source](../src/main.cpp), T04–T15 task documentation and the implementation PRs referenced in Section 3.

### AI assistance

ChatGPT (OpenAI) assisted with drafting and revising the architecture documentation, checking function relationships, struct fields, input/output contracts and algorithm descriptions against the integrated source, and identifying outdated integration statements. Ly Ly is responsible for reviewing, understanding and verifying the documentation against the submitted implementation.
