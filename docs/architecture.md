# Program Architecture

## 1. Purpose

The Smart Retail program reads daily store metrics from a CSV file, validates the input data, calculates key performance indicators (KPIs), checks alert conditions, and provides reporting functions.

The current executable demonstrates CSV loading and daily KPI calculation. Reporting functions for T12-T14 are implemented in the same source file and can be tested separately.

## 2. Overall Program Flow

The current execution flow is:

1. `main()` creates a vector of `DayRecord`.
2. `main()` calls `loadDailyStore()` to read and validate the CSV file.
3. `loadDailyStore()` parses each row and stores valid records in the vector.
4. If loading fails, `main()` returns an error code.
5. If loading succeeds, `main()` displays the number of valid records.
6. `main()` iterates through the records and calls `calculateKPI()` for each record.
7. `main()` displays the conversion rate and target achievement.

The reporting functions T12-T14 are implemented but are not currently called by `main()`.

## 3. Data Structures

All program structures are defined in `src/main.cpp`.

### 3.1. `DayRecord`

Stores the daily metrics for one store.

| Field | Type | Description |
|---|---|---|
| `date` | `string` | Record date |
| `store_id` | `string` | Store identifier |
| `visitors` | `int` | Number of visitors |
| `orders` | `int` | Number of orders |
| `revenue` | `long long` | Actual revenue |
| `target_revenue` | `long long` | Target revenue |
| `stockouts` | `int` | Number of out-of-stock products |

**CSV mapping:** The CSV column remains named `stockout_products` and is mapped to the C++ field `stockouts`.

### 3.2. `Alert`

Stores alert information produced by the general alert-checking functions.

| Field | Type | Description |
|---|---|---|
| `severity` | `int` | Alert severity: 3 = HIGH, 2 = MEDIUM |
| `type` | `string` | Alert category |
| `detail` | `string` | Alert details |
| `action` | `string` | Suggested action |

### 3.3. `KPIResult`

Stores the result of daily KPI calculations.

| Field | Type | Description |
|---|---|---|
| `conversion` | `double` | Conversion rate |
| `targetAchievement` | `double` | Target achievement percentage |
| `conversionValid` | `bool` | Indicates whether conversion can be calculated |

### 3.4. `ReportAlert`

Stores alert information used by the T12 daily KPI report.

| Field | Type | Description |
|---|---|---|
| `severity` | `string` | Display severity, such as HIGH or MEDIUM |
| `name` | `string` | Alert name |
| `action` | `string` | Proposed action |
| `priority` | `int` | Sorting priority |

### 3.5. `StoreSummary`

Stores summary statistics calculated for a selected store by T14.

| Field | Type | Description |
|---|---|---|
| `highAlertDays` | `int` | Number of days with HIGH alerts |
| `totalDays` | `int` | Total available records for the store |
| `hasValidConversion` | `bool` | Indicates whether a valid conversion rate exists |
| `lowestConversion` | `double` | Lowest valid conversion rate |
| `lowestConversionDate` | `string` | Date of the lowest conversion rate |
| `longestAlertStreak` | `int` | Longest consecutive sequence of days with alerts |
| `streakStartDate` | `string` | Start date of the longest alert streak |
| `streakEndDate` | `string` | End date of the longest alert streak |

## 4. Main Source File

The program is consolidated into:

- `src/main.cpp`: Contains all data structures, date validation, CSV loading, general alert checks, KPI calculations, and reporting functions for T12-T14.

The implementation is no longer separated into individual `.h` and `.cpp` files for these components.

## 5. Core Functions and Responsibilities

### 5.1. Data Loading and Validation

- `isValidDate(const string& date)`: Checks whether a date is valid.
- `loadDailyStore(const string& path, vector<DayRecord>& records)`: Reads the CSV file, validates its header and rows, and stores valid records in the output vector.

### 5.2. General Alert Checking

These functions receive a `DayRecord` and an `Alert` reference. They return `true` when the corresponding alert condition is met.

- `checkInventory()`: Checks whether stockouts exceed 3.
- `checkConversion()`: Checks whether conversion is below 20%, provided that visitors are greater than 0.
- `checkTarget()`: Checks whether target achievement is below 80%, provided that target revenue is greater than 0.

### 5.3. KPI Calculation

- `calculateKPI(const DayRecord& d)`: Returns a `KPIResult` containing conversion, target achievement, and conversion validity.
- `calculateConversionRate(const DayRecord& record)`: Returns the conversion rate, or `-1.0` when visitors equal 0.
- `calculateTargetAchievement(const DayRecord& record)`: Returns target achievement, or `0.0` when target revenue is not positive.

### 5.4. Reporting Functions

**T12 — Daily KPI Report**

`printReport(records, storeId, date)`:

- Finds the requested store and date.
- Finds the most recent earlier available record for comparison.
- Calculates daily KPIs and changes from the previous available date.
- Generates inventory, conversion, and sales alerts.
- Sorts alerts by priority, with HIGH alerts before MEDIUM alerts.
- Displays the report and proposed actions.

**T13 — KPI Trend Report**

`printTrend(records, storeId)`:

- Filters records for the selected store.
- Sorts the records by date in ascending order.
- Calculates conversion and target achievement for each record.
- Generates alert codes: `INV`, `CONV`, and `SALES`.
- Displays the KPI trend for all available records.

**T14 — Store Summary Report**

`calculateSummary(records, storeId)`:

- Filters records for the selected store.
- Sorts records by date in ascending order.
- Counts days with HIGH alerts.
- Finds the lowest valid conversion rate and its date.
- Identifies the longest consecutive alert streak.
- Returns the results in a `StoreSummary`.

`printSummary(summary, storeId)`:

- Receives a previously calculated `StoreSummary`.
- Displays HIGH-alert statistics, the lowest conversion rate, and the longest alert streak.

## 6. Function Relationships

### 6.1. Current Main Execution

The current `main()` function calls:

```text
main()
 ├── loadDailyStore()
 │    └── isValidDate()
 └── calculateKPI() [for each valid DayRecord]
```

After calculating each record's KPI, `main()` displays the conversion rate and target achievement.

### 6.2. Reporting Function Relationships

The reporting functions are implemented independently of the current `main()` execution flow.

```text
T12: printReport()
 ├── calculateConversionRate()
 ├── calculateTargetAchievement()
 └── ReportAlert sorting

T13: printTrend()
 ├── calculateConversionRate()
 └── calculateTargetAchievement()

T14: calculateSummary()
 ├── calculateConversionRate()
 └── calculateTargetAchievement()

T14: printSummary()
 └── Receives StoreSummary
```

`printSummary()` does not call `calculateSummary()` internally. The summary must be calculated separately and passed to the printing function.

## 7. Input and Output

### 7.1. Input

- CSV file containing daily store metrics.
- CSV fields include date, store ID, visitors, orders, revenue, target revenue, and `stockout_products`.
- Reporting functions receive records and the required store ID and/or date as parameters.

### 7.2. Output

- CSV loading success or failure.
- Warnings for invalid rows.
- Total number of valid records.
- Daily conversion rate and target achievement.
- T12 daily KPI report, including comparisons and alerts.
- T13 KPI trend report.
- T14 store summary report.

The T12-T14 outputs are produced when their respective reporting functions are invoked.

## 8. Data Validation

The CSV loading process checks:

- CSV column count.
- CSV header.
- Date format and validity.
- Numeric values.
- Required field values.

Invalid rows are skipped with a warning. Valid rows are converted into `DayRecord` objects and stored in a vector.

## 9. Algorithms

### 9.1. Conversion Rate

When visitors are greater than zero:

`Conversion Rate = (Orders / Visitors) × 100`

When visitors are zero, the conversion rate is invalid and is represented as `-1.0` by `calculateConversionRate()`.

### 9.2. Target Achievement

When target revenue is greater than zero:

`Target Achievement = (Revenue / Target Revenue) × 100`

When target revenue is not positive, `calculateTargetAchievement()` returns `0.0`.

### 9.3. Alert Conditions

| Alert | Condition | Severity |
|---|---|---|
| Inventory Issue | `stockouts > 3` | HIGH |
| Low Conversion | `visitors > 0` and conversion `< 20%` | HIGH |
| Sales Below Target | `target_revenue > 0` and achievement `< 80%` | MEDIUM |

### 9.4. Sorting

T12 sorts alerts by priority using bubble sort, placing HIGH alerts before MEDIUM alerts.

T13 and T14 sort store records by date in ascending order using bubble sort.

### 9.5. Store Summary

T14 processes the selected store's records in chronological order to calculate:

- Total available days.
- Number of days with HIGH alerts.
- Lowest valid conversion rate.
- Longest consecutive alert streak.

A day contributes to the alert streak when it has at least one inventory, conversion, or sales alert.

## 10. Implementation Scope

- Data structures, validation, CSV loading, alert checking, KPI calculation, and T12-T14 reporting functions are implemented in `src/main.cpp`.
- The current `main()` execution demonstrates CSV loading and daily KPI calculation.
- T12-T14 reporting functions are implemented and can be tested separately.
- The reporting functions are not currently integrated into the `main()` execution flow.

## 11. Sources, Traceability and AI Declaration

### Project Requirements
- Lecturer-provided Project Brief P6 – Store Intelligence & Alert Engine.
- Lecturer-provided SmartRetail Submission Guide.
- Team README and task assignment table.

### Reviewed GitHub Artifacts
- [CSV loading and validation – PR #9](https://github.com/Dynamightyy/smartretail-p6-group06/pull/9).
- [KPI calculation – PR #12](https://github.com/Dynamightyy/smartretail-p6-group06/pull/12).
- [Overall/core architecture – PR #13](https://github.com/Dynamightyy/smartretail-p6-group06/pull/13).
- [Reporting T12–T14 – PR #17](https://github.com/Dynamightyy/smartretail-p6-group06/pull/17).

### AI Assistance
ChatGPT (OpenAI) was used to compare project requirements with the team's GitHub source, organize the program architecture, draft English technical descriptions, and identify integration issues. The team is responsible for verifying the accuracy of the content and ensuring that this document reflects the actual final implementation.
