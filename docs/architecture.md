# SmartRetail P6 — Software Architecture (T16)

**Project:** P6 — Store Intelligence & Alert Engine  
**Course:** Fundamentals of Programming (C++17)  
**Team:** Group 06  
**Documentation task:** T16 — Overall flow, function relationships, data structures, input/output, and algorithms  
**Document status:** Integration draft, reviewed against the project brief and GitHub sources on **2026-12-03**. Update the implementation-status sections after the remaining PRs are merged.

> **Read this first — design versus implementation.** Sections 1–5 explain the **required, intended final system**, and explicitly identify the parts that have already been implemented. As checked on 2026-12-03, `main` contains the CSV loader and KPI calculations; it does **not yet provide the full command-line reporting, alert, TREND and SUMMARY pipeline**. These features must not be described as integrated until the final `src/main.cpp` is verified. PR #17 (reporting), #18 (alert rules), #19 (core alerts), and #20 (T04–T05 documentation) were open at the time of review.

## 1. Overall Program Flow

### 1.1 Project objective

The program reads daily operating metrics for multiple stores from **one `daily_store.csv` file per run**, validates the data, selects a store and date, calculates KPIs, generates and prioritizes alerts, proposes actions for manager review, and produces daily, TREND, and SUMMARY reports on the console.

### 1.2 Overall flowchart (required)

![Overall SmartRetail P6 program flow](flowcharts/T22-main-flow.png)

- [Open the editable overall flowchart](flowcharts/T22-main-flow.drawio) — draw.io source, T22.
- [Read overall-flow pseudocode and assumptions](flowcharts/T22-main-flow.md).
- This overall flowchart is a **target design**. Its documented status is not proof that every step is already wired into the production entry point.

### 1.3 Control flow and failure branches

1. **Read command-line arguments.** Intended syntax: `p6 <data_folder> [store_id] [date]`. If `store_id` is absent, use `S001`. If `date` is absent, choose the latest available date for the selected store. Reject invalid arguments with a clear message.
2. **Open the CSV file.** Resolve `<data_folder>/daily_store.csv` and open it with `ifstream`. **If the file cannot be opened, print an error and stop without crashing.**
3. **Validate the input.** Read and check the exact seven-column header. For each subsequent row, check its column count, date, required identifiers, and numeric fields. **Print a line-numbered warning to `cerr` and skip an invalid row**; continue with other rows. Stop with a clear error for an invalid header or unusable dataset.
4. **Select records.** Filter validated records for the requested store, sort by date, identify the requested/latest date, and find the nearest **previous available date** for that store. A missing calendar date is not necessarily an error.
5. **Calculate KPIs.** Compute conversion and target achievement. When `visitors = 0`, conversion is **`n/a`**, not `0%`, and must not be used as the lowest valid conversion.
6. **Evaluate one day.** Apply all three independent alert rules in the prescribed order, sort the alert list by severity using a **stable bubble sort**, and produce one recommendation per alert with a `PENDING` approval status.
7. **Print the daily report.** Show selected store/date, metrics, KPI values, changes from the previous available date (if any), alerts, and recommended actions.
8. **Generate TREND and SUMMARY.** Process every available date for the selected store in ascending date order, applying the same KPI/alert conditions throughout.
9. **Finish.** The mandatory program prints results; it does not automatically approve any proposed action or write an output report file.

### PR #15 single-file integration update

On `feature/m2-data-loader` (commit `76169cc`), the
Data Loader is integrated directly into `src/main.cpp`.

The current entry point:
- Accepts an optional dataset directory through `argv[1]`.
- Defaults to `data/sample` when no directory is supplied.
- Builds `<data_folder>/daily_store.csv` and calls
  `loadDailyStore(filePath, records)`.
- Prints the number of accepted records and calculates KPIs
  for each accepted record.
- Returns a nonzero exit code when loading fails.

The standalone build command is:

```bash
g++ -std=c++17 -Wall -Wextra src/main.cpp -o bin/p6.exe
```

The loader has been verified against the sample, full, empty,
and dirty datasets, plus nine additional boundary scenarios.

The complete store/date selection and daily/TREND/SUMMARY
reporting workflow still requires final integration.
### 1.4 Actual `main` behavior at the review checkpoint

The verified `src/main.cpp` on the `main` branch currently:

- Creates `vector<DayRecord> records` and calls `loadDailyStore("data/sample/daily_store.csv", records)`.
- Prints `Total records: ...` on successful loading.
- Iterates over accepted records, calls `calculateKPI(...)`, and prints their conversion and target-achievement percentages.
- Returns `1` if loading fails and `0` otherwise.

**It does not yet accept the documented command-line arguments, select a store/date, call the alert engine, or print the complete daily/TREND/SUMMARY sections.** The final architecture and README must be reconciled with the integrated implementation before the submission tag.

## 2. Core Function: Daily Alert Generation

The designated core function is **`evaluateDay(const DayRecord& d)`** (T10). It receives one validated store/day record and gathers the alerts generated by three rule-checking helpers (T09). The core design and the checked feature-branch implementation are documented in T22.

### 2.1 Core flowchart (required)

![Core evaluateDay flowchart](flowcharts/T22-evaluate-day.png.drawio.png)

- [Core flowcharts, full pseudocode, threshold explanations and verification](flowcharts/T22-core-alerts.md).
- [Editable draw.io source](flowcharts/SmartRetail_P6_Flowchart.drawio) — page `evaluateDay`; also contains `sortAlerts`.

### 2.2 Alert conditions — exact boundaries

| Rule order | Function | Alert is generated when | Severity | Suggested action |
| --- | --- | --- | --- | --- |
| 1 | `checkInventory(d, alert)` | `d.stockouts > 3` | HIGH (`3`) | Check and restock shelves |
| 2 | `checkConversion(d, alert)` | `d.visitors > 0` **and** `100 * d.orders / d.visitors < 20` | HIGH (`3`) | Review customer engagement |
| 3 | `checkTarget(d, alert)` | `d.target_revenue > 0` **and** `100 * d.revenue / d.target_revenue < 80` | MEDIUM (`2`) | Add staff support |

These comparisons are **strict**. Exactly `3` stockouts, `20.00%` conversion, or `80.00%` achievement does **not** trigger the corresponding alert. With zero visitors, the conversion rule is skipped, but inventory and target rules must still be considered. All three rules are tested independently; one alert does not prevent another.

### 2.3 Core pseudocode

```text
FUNCTION evaluateDay(d : DayRecord) RETURNS vector<Alert>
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

    sortAlerts(alerts)
    RETURN alerts
END FUNCTION
```

### 2.4 Stable bubble sort and proposed-action status

![Stable alert sorting flowchart](flowcharts/T22-sort-alerts.png.drawio.png)

`sortAlerts(alerts)` compares adjacent items and **swaps only when the left item's severity is strictly lower than the right item's severity**. Therefore HIGH alerts precede MEDIUM alerts, while alerts with the same severity preserve their original rule order. The source also uses an early-exit flag when a pass makes no swaps.

The feature-branch `Alert` structure verified for T09/T10 contains `severity`, `type`, `detail`, and `action`. **It has no `status` member.** The required `PENDING` label belongs to the proposed-action/reporting stage (T11/T12) and must not be falsely attributed to `evaluateDay()` itself.

## 3. Function Relationships and Data Structures

### 3.1 Verified call tree on `main` (2026-12-03)

This tree describes the actual production entry point at the review checkpoint:

```text
main()
|-- loadDailyStore("data/sample/daily_store.csv", records)
|   `-- isValidDate(date)              [for each candidate CSV row]
`-- calculateKPI(record)              [for each accepted row]
```

The current `main()` does **not** invoke the reporting functions added on the unmerged report feature branch.

### 3.2 Intended final function / module relationship

The following is a **design and task-responsibility tree**, not yet a verified C++ call graph. Exact signatures and calls must be updated after integration. A named function below is not necessarily present in `main` yet.

```text
main()                                  [T15 - orchestration]
|-- loadDailyStore(path, records)       [T04-T05 - input, validation]
|   `-- isValidDate(date)
|-- filterStoreDays(...)                [T07 - select store]
|-- sortDaysByDate(...)                 [T07 - chronological ordering]
|-- findDay(...)                        [T07 - date search; recursion required]
|-- previousDay(...)                    [T07 - nearest earlier available date]
|-- calculateKPI(...)                   [T06 - conversion and achievement]
|-- compareDays(...)                    [T08 - KPI change in percentage points]
|-- evaluateDay(...)                    [T09-T10 - alerts for selected day]
|   |-- checkInventory(...)
|   |-- checkConversion(...)
|   |-- checkTarget(...)
|   `-- sortAlerts(...)                 [stable severity order]
|-- createProposedActions(...)          [T11 - PENDING recommendations]
|-- printReport(...)                    [T12 - daily output]
|-- printTrend(...)                     [T13 - per-date trend]
|-- calculateSummary(...)              [T14 - compute aggregates]
`-- printSummary(...)                  [T14 - display summary]
```

**Implementation caution:** PR #17 currently implements `printReport`, `printTrend`, `calculateSummary`, and `printSummary` in `src/report.cpp`, but duplicates parts of KPI computation and alert generation instead of consuming the final shared implementations. Its `main.cpp` still does not call those report functions. Integration owners must choose one consistent set of shared interfaces and preserve already-merged behavior.

### 3.3 Shared C++ data structures

| Struct | Fields and types | Responsibilities and status |
| --- | --- | --- |
| `DayRecord` | `date: string`; `store_id: string`; `visitors: int`; `orders: int`; `revenue: long long`; `target_revenue: long long`; `stockouts: int` | Validated daily store input. **Implemented on `main` (T04–T05).** |
| `KPIResult` | `conversion: double`; `targetAchievement: double`; `conversionValid: bool` | KPI calculation result. **Implemented on `main` (T06).** |
| `Alert` (T09/T10) | `severity: int`; `type: string`; `detail: string`; `action: string` | One generated alert, with numeric severity HIGH=3/MEDIUM=2. **Verified on alert feature PRs; not yet integrated on `main`.** |
| `StoreSummary` (T14) | `highAlertDays: int`; `totalDays: int`; `hasValidConversion: bool`; `lowestConversion: double`; `lowestConversionDate: string`; `longestAlertStreak: int`; `streakStartDate: string`; `streakEndDate: string` | Summary of one store's available-day data. **Defined in PR #17, not yet integrated on `main`.** |

**CSV-to-struct mapping:** The header column `stockout_products` maps to C++ field `DayRecord.stockouts`. For all dates, use strings validated as `YYYY-MM-DD`; for all revenue fields, use `long long` because the amounts are integer VND.

**Shared-interface risk:** PR #17 declares a different local `Alert` with `severity: string`, `name: string`, `action: string`, `priority: int`. This is **not identical** to the T09/T10 `Alert`. The team must settle a single alert representation or a deliberate conversion layer before integration; do not silently describe both as one struct.

### 3.4 Task ownership and documentation references

| Tasks | Assigned area | Architectural role | Relevant source / PR |
| --- | --- | --- | --- |
| T04–T05 | Data input and validation — team leader | Read, validate and store `DayRecord` objects | Merged [PR #9](https://github.com/Dynamightyy/smartretail-p6-group06/pull/9); T04–T05 docs [PR #20](https://github.com/Dynamightyy/smartretail-p6-group06/pull/20) |
| T06–T08 | KPI and date processing — Thu Hoài | KPIs, store/date search and comparison | [T06 KPI document](flowcharts/T06-kpi.md), merged [PR #12](https://github.com/Dynamightyy/smartretail-p6-group06/pull/12); T07/T08 integration still to verify |
| T09–T11 | Alert engine and proposed actions — Bích Thủy | Alert rules, stable sorting, `PENDING` actions | [Core documentation](flowcharts/T22-core-alerts.md), [PR #18](https://github.com/Dynamightyy/smartretail-p6-group06/pull/18), [PR #19](https://github.com/Dynamightyy/smartretail-p6-group06/pull/19); T11 integration to verify |
| T12–T14 | Report, TREND and SUMMARY — Thanh Thảo | Format daily output, per-date trend, aggregates | [PR #17](https://github.com/Dynamightyy/smartretail-p6-group06/pull/17) (open at review checkpoint) |
| T15–T16 | Main integration and architecture — team leader | Final entry point, interfaces and system documentation | `src/main.cpp` and this file |
| T22 | Overall and core flowcharts — Thu Hoài | Overall design and core algorithm documentation | [T22 overall](flowcharts/T22-main-flow.md), [T22 core](flowcharts/T22-core-alerts.md); merged [PR #13](https://github.com/Dynamightyy/smartretail-p6-group06/pull/13) |

## 4. Input, Output and Project Boundaries

### 4.1 Required input contract

The mandatory P6 program reads **one CSV input file** per execution, named `daily_store.csv` within the chosen dataset directory.

**Exact header:**

```csv
date,store_id,visitors,orders,revenue,target_revenue,stockout_products
```

| Input | Valid value / interpretation |
| --- | --- |
| `date` | A real calendar date in `YYYY-MM-DD` format, including leap-year rules |
| `store_id` | Non-empty store identifier; records from multiple stores can be interleaved |
| `visitors`, `orders`, `stockout_products` | Non-negative integers |
| `revenue` | Non-negative integer VND, stored as `long long` |
| `target_revenue` | Strictly positive integer VND, stored as `long long` |
| CSV row | Exactly seven comma-separated fields; the project brief assumes fields do not contain commas |

The required dataset categories are `data/sample/`, `data/full/`, `data/edge/dirty/`, and **`data/edge/empty/` according to the submission guide**. In the checked repository snapshot, the actual directory is spelled **`data/edge/emty/`**. This inconsistency must be reconciled before copying build/test commands into the final README; the document must not pretend both names are identical.

**Error handling:** A missing CSV or invalid header produces a clear error. Bad data rows are skipped with a warning to `cerr` that includes the line number. A dataset with no usable records must be handled without a crash, even if the initial CSV header is present.

### 4.2 Command-line contract

The *required final* command line is:

```text
p6 <data_folder> [store_id] [date]
```

Example from the lecturer's sample:

```powershell
.\bin\p6.exe data/sample S001 2026-08-21
```

`store_id` defaults to `S001`; omitted date means the latest available date of the selected store. This argument-handling functionality was **not** present in `main.cpp` at the review checkpoint.

### 4.3 Required console output

| Output section | Required contents |
| --- | --- |
| **DAILY STORE REPORT** | Store and selected date; visitors; orders; revenue; conversion; target achievement; stockouts |
| **Previous available day** | Compare selected-day KPIs with the nearest earlier data record for the *same store*, using percentage-point differences |
| **ALERTS** | Applicable Inventory Issue, Low Conversion and Sales Below Target messages, sorted HIGH then MEDIUM, with equal-severity rule order preserved |
| **RECOMMENDED ACTIONS** | One proposed action for each alert; each starts as `PENDING` |
| **TREND** | Every available date of the selected store: conversion, target achievement, stockouts, and an alert **severity-letter sequence** such as `HHM` (or `-` if no alerts) |
| **SUMMARY** | HIGH-alert days / total available days; date of lowest valid conversion; longest alert streak length/start/end, earliest sequence on ties |
| **Errors / warnings** | Clear messages for missing input, invalid rows, and unavailable store/date; invalid CSV rows include a source line number |

**Important difference to resolve:** PR #17 currently formats the TREND alert column as rule-name codes (`INV`, `CONV`, `SALES`). The P6 specification's mandatory example is a **severity-letter sequence**, e.g., `HHM`. The final output must match the lecturer's required interpretation, not simply the current report-module formatting.

The mandatory implementation writes reports to **standard output**, not to a generated CSV, PDF, or database. The optional decision extension may append to `approvals.csv`, but that extension is **not part of the required P6 implementation**.

### 4.4 What this project does NOT do

- **No automatic approval:** recommendations are initially `PENDING`; the program cannot silently mark them `APPROVED`.
- **No replenishment quantity calculation:** the alerts recommend actions but do not calculate how much to order.
- **No processing of unrelated SmartRetail projects' CSV files:** mandatory P6 consumes `daily_store.csv` only.
- **No classes, pointers, or inheritance:** Section 5 of the P6 project brief explicitly prohibits using classes, pointers, and inheritance. The program must use the permitted course techniques, including functions, structs, vectors, strings, file I/O, references, manually implemented searching and sorting, and recursion.
  
- **No calendar-day assumption:** “previous day” and alert streaks use available records; a missing date in the calendar does not automatically break a streak.

## 5. Algorithms, Searching, Sorting and Recursion

| Technique | Used for | Key rule | Implementation checkpoint |
| --- | --- | --- | --- |
| `ifstream` + `getline` | Scan CSV rows | Read sequentially; skip bad rows with warnings | Present in `main` CSV loader |
| Calendar-date validation | Reject malformed dates | Check syntax, ranges, month lengths, leap years | `isValidDate()` in `main` |
| Store filtering | Select data for a single `store_id` | Interleaved stores must not contaminate each other's report | Required; reporting PR has filtering; final integration pending |
| Manual chronological sort | Produce ascending store dates | Valid `YYYY-MM-DD` strings sort chronologically as strings | Bubble sort is present in PR #17 report functions; integration pending |
| Previous-available-record lookup | Find comparison day | Choose the maximum date **strictly less than** selected date for the same store | Present in PR #17 report logic; T07/T08 shared integration pending |
| **Recursive date search** | Find the selected date in the sorted list | At least one actual recursive function must exist in final C++ source | **Required by brief; not verified in current `main`** |
| Stable bubble sort of alerts | Display HIGH before MEDIUM | Swap adjacent alerts only on a **strict** severity inversion | Implemented and independently reviewed in T10 feature branch; not yet integrated into `main` |
| Longest alert streak scan | Compute SUMMARY over available dates | Count consecutive **available** records with an alert; keep earliest on equal maximum lengths | Present in PR #17, final integration pending |

### 5.1 Stable sorting example

For a selected day triggering all three rules in order, the input alerts are:

```text
Inventory Issue (HIGH), Low Conversion (HIGH), Sales Below Target (MEDIUM)
```

The sorted result is identical, because the HIGH alerts are tied and must retain rule order. This requires a **stable** algorithm; the T10 implementation uses the comparison `alerts[i].severity < alerts[i + 1].severity` and therefore does not swap equal-severity alerts.

### 5.2 Missing dates, zero denominators and ties

- If 2026-08-18 is missing for a store, and valid records exist on 2026-08-17 and 2026-08-19, the previous available record for 2026-08-19 is 2026-08-17.
- If `visitors = 0`, `conversionValid = false`; print `n/a`, do not divide by zero, do not trigger Low Conversion, and exclude that row from lowest-valid-conversion selection.
- If several days tie for the lowest valid conversion, select the **earliest date**.
- If several alert streaks tie for the greatest length, select the streak that occurs **first** in ascending available-date order.

## 6. Integration Readiness and Final Verification

This section is **a review checklist, not a claim that the whole project already works**. The lecturer's guide requires the architecture to match final names, fields, flowcharts, and source code.

### 6.1 Known issues to reconcile

1. **Single-file production requirement:** The submission guide (sections 2.2 and 2.5) says the final program should be contained in `src/main.cpp`; PR #17 currently adds `src/report.cpp`, `src/data_loader.cpp`, and headers. Agree on a compliant integration approach and confirm the documented `g++ -std=c++17 -Wall -Wextra src/main.cpp ...` command succeeds.
2. **Preserve previously merged code:** PR #17 replaces the contents of `src/main.cpp` and removes `calculateKPI()` from the merged T06 implementation. The merged KPI functions must not disappear during integration.
3. **Avoid duplicate loader and alert interfaces:** T04–T05, PR #15 and PR #17 include overlapping CSV-loading implementations; T09/T10 and PR #17 use different `Alert` shapes. Preserve one coherent implementation or explicitly adapt between representations.
4. **Connect reporting calls:** The reporting PR has T12–T14 functions but its `main()` currently only loads CSV and prints a record count. The entry point must invoke the required daily report, TREND and SUMMARY using selected store/date arguments.
5. **Match the mandated TREND format:** The spec shows alert **severity initials** (`HHM`), not `INV, CONV, SALES`.
6. **Implement the required recursive function:** The brief mandates at least one recursive function. Verify a real recursive call in the final source; a planned function name in a diagram is not sufficient.
7. **Resolve dataset folder spelling:** The brief/guide use `data/edge/empty`, while the checked repository has `data/edge/emty`. Update paths consistently and retain lecturer-provided test data.
8. **Avoid competing edits to T16:** PR #17 also changes `docs/architecture.md`, although T16 is the leader's assigned deliverable. Coordinate the final file ownership to avoid overwriting this document.
9. **Honor course language restrictions:** Verify that production code follows the brief's sessions 1–7 scope; PR #17 currently uses pointer variables inside reporting code and should be checked against the instructor's “no pointers” requirement.
10. **Verify empty data behavior:** The merged CSV loader may return `true` when a valid header is followed by no accepted data rows. The required empty-dataset case must still report no data without crashing.

### 6.2 Pre-submission checklist

- [ ] All required code modules are integrated without removing already-merged functions.
- [ ] The final entry point accepts `p6 <data_folder> [store_id] [date]` and applies both documented defaults.
- [ ] The final `src/main.cpp` has the expected struct fields, signatures, call order, and a real recursive function.
- [ ] Flowchart T22 and this document match the **final** integrated call graph.
- [ ] The exact compiler command in README builds with `-std=c++17 -Wall -Wextra` without warnings.
- [ ] Required report output matches the lecturer's sample: `S001`, `2026-08-21`, with three alerts in `HIGH, HIGH, MEDIUM` order, severity-code trend `HHM`, and `PENDING` actions.
- [ ] Test `data/sample`, `data/full`, `data/edge/dirty`, and the intended empty-data directory without crashing.
- [ ] `tests/test_cases.md` records Expected and **actual observed** results for all seven required cases, including strict thresholds and zero visitors.
- [ ] All Markdown images/links render from GitHub repository-relative paths.
- [ ] The final architecture PR has been reviewed by a different team member before merge.

## 7. Sources, Traceability and AI Declaration

### Project requirements

- Lecturer-provided **Project Brief P6 — Store Intelligence & Alert Engine**: input and error handling (§3), functional rules (§4), course technical requirements (§5), sample output (§6), and tests (§7).
- Lecturer-provided **SmartRetail Submission Guide**: mandated folder structure (§2.2), task flowcharts (§2.5–2.6), the five required architecture contents (§3), and the final checklist (§7).
- Team [README and task assignment table](../README.md).

### Reviewed GitHub artifacts

- [CSV loading and validation — merged PR #9](https://github.com/Dynamightyy/smartretail-p6-group06/pull/9).
- [KPI calculation — merged PR #12](https://github.com/Dynamightyy/smartretail-p6-group06/pull/12) and [T06 pseudocode](flowcharts/T06-kpi.md).
- [Overall/core architecture diagrams — merged PR #13](https://github.com/Dynamightyy/smartretail-p6-group06/pull/13), [T22 overall](flowcharts/T22-main-flow.md), and [T22 core](flowcharts/T22-core-alerts.md).
- [T09 rule checks — PR #18](https://github.com/Dynamightyy/smartretail-p6-group06/pull/18) and [T10 evaluateDay/sortAlerts — PR #19](https://github.com/Dynamightyy/smartretail-p6-group06/pull/19).
- [Reporting T12–T14 — PR #17](https://github.com/Dynamightyy/smartretail-p6-group06/pull/17), including proposed `report.cpp` and report test documents.
- [T04–T05 flowchart and pseudocode — PR #20](https://github.com/Dynamightyy/smartretail-p6-group06/pull/20).

### AI assistance

ChatGPT (OpenAI) was used to compare the lecturer-provided requirements with the team's GitHub source, organize the program architecture, draft the English technical descriptions, and identify integration issues. The team leader and reviewers are responsible for verifying accuracy and updating this document to reflect the **actual final compiled program**.


## Data Loader Module (PR #15)

### Implementation

- `src/main.cpp`: Contains the DayRecord structure, CSV loading and validation, KPI calculation, date processing, and alert evaluation. The production program follows the single-file requirement.

### CSV Validation

The loader validates:

1. The CSV header and field count.
2. Calendar dates in YYYY-MM-DD format.
3. Required store identifiers.
4. Non-negative visitors, orders, revenue and stockouts.
5. Strictly positive target revenue.
6. Integer ranges for visitors, orders and stockouts.

Invalid rows are skipped with line-numbered warnings.
Valid records are stored in vector<DayRecord>.

The CSV column stockout_products maps to DayRecord.stockouts.

The loader returns false if the file cannot be opened,
the header is invalid, or no valid records are found.
