
# T15 - Main Integration and Command-Line Interface

**Owner:** Luu Thi Ly Ly  
**Reviewer:** Truong Pham Thu Hoai
**Source:** `src/main.cpp`  
**Function:** `main()`  
**Pull Request:** [#33](https://github.com/Dynamightyy/smartretail-p6-group06/pull/33)

## 1. Purpose

Integrate the existing T04-T14 modules into the production
entry point, handle command-line arguments, select the requested
store and date, handle errors, and generate the complete report.

## 2. Input and Output

### Input

- `argc`: Number of command-line arguments.
- `argv`: Array of command-line arguments.
- `dataFolder`: Folder containing `daily_store.csv`.
- `storeId`: Selected store identifier (default: S001).
- `selectedDate`: Selected date (default: latest available date
  of the selected store).

Command-line syntax:

`p6 <data_folder> [store_id] [date]`

### Output

- Daily Store Report.
- Alerts and Recommended Actions.
- Trend report.
- Store summary.
- Error messages through `cerr` when applicable.
- Return 0 on successful execution.
- Return 1 on unsuccessful execution.

## 3. Flowchart

![T15 Main Integration Flowchart](T15-main-integration.drawio.png)

[Editable draw.io source](T15-main-integration.drawio)

## 4. Pseudocode

```text
FUNCTION main(argc, argv) RETURNS int

    IF argc < 2 OR argc > 4 THEN
        PRINT TO cerr:
            "Usage: p6 <data_folder> [store_id] [date]"
        RETURN 1
    END IF

    dataFolder <- argv[1]
    filePath <- dataFolder + "/daily_store.csv"

    storeId <- "S001"
    selectedDate <- ""

    IF argc >= 3 THEN
        storeId <- argv[2]
    END IF

    IF argc = 4 THEN
        selectedDate <- argv[3]
    END IF

    DECLARE records AS empty vector<DayRecord>

    IF loadDailyStore(filePath, records) = false THEN
        RETURN 1
    END IF

    IF records IS EMPTY THEN
        PRINT TO cerr:
            "Error: No valid records found."
        RETURN 1
    END IF

    storeDays <- filterStoreDays(records, storeId)

    IF storeDays IS EMPTY THEN
        PRINT TO cerr:
            "Error: No data found for store " + storeId
        RETURN 1
    END IF

    CALL sortDaysByDate(storeDays)

    IF argc < 4 THEN
        selectedDate <- storeDays.back().date
    END IF

    currentIndex <- findDay(
        storeDays,
        selectedDate,
        0,
        SIZE(storeDays) - 1
    )

    IF currentIndex = -1 THEN
        PRINT TO cerr:
            "Error: Date " + selectedDate
            + " not found for store " + storeId
        RETURN 1
    END IF

    IF printReport(cout, records, storeId,
                   selectedDate) = false THEN
        RETURN 1
    END IF

    IF printTrend(cout, records, storeId) = false THEN
        RETURN 1
    END IF

    summary <- calculateSummary(records, storeId)

    CALL printSummary(cout, summary)

    RETURN 0

END FUNCTION
```

## 5. Module Dependencies

| Task | Function | Responsibility |
| --- | --- | --- |
| T04-T05 | `loadDailyStore()` | Load and validate CSV records |
| T07 | `filterStoreDays()` | Select records for the requested store |
| T07 | `sortDaysByDate()` | Sort records chronologically |
| T07 | `findDay()` | Recursively search for the selected date |
| T12 | `printReport()` | Print daily KPIs, comparisons, alerts and proposed actions |
| T13 | `printTrend()` | Print the trend for all available store dates |
| T14 | `calculateSummary()` | Calculate store summary statistics |
| T14 | `printSummary()` | Display summary statistics |

T06, T08, T09, T10 and T11 are reused indirectly through
the reporting functions. Their implementations are not
duplicated or modified by T15.

## 6. Error Handling

| Condition | Program behaviour | Return value |
| --- | --- | --- |
| Invalid argument count | Print usage message | 1 |
| CSV loading failure | Stop after loader error | 1 |
| No valid records | Print empty dataset error | 1 |
| Store not found | Print store error | 1 |
| Date not found | Print date error | 1 |
| Daily report failure | Stop after report error | 1 |
| Trend report failure | Stop after trend error | 1 |
| Successful execution | Complete all report sections | 0 |

Invalid CSV rows are handled by the existing input module.
Valid records continue to be processed.

The selected date is validated in main() before report generation.
The reporting functions retain their own input checks.

The UNIT_TEST preprocessor guard is preserved to allow
the existing test drivers to reuse the shared implementation.

## 7. Testing

Mandatory test cases and expected outputs:

- [Test case matrix](../../tests/test_cases.md)
- [Expected outputs](../../tests/expected/)

Additional T15 checks cover default arguments, missing and excess
arguments, missing stores, missing dates, and missing input files.

Official system-test Actual and Pass/Fail records are maintained
under T18.

### Local execution evidence

The following screenshots document preliminary development
and module integration, not the final report output:

- [Initial build](../images/T15/T15-preview-build.png)
- [T08 integration](../images/T15/T15-T08-integration.png)
- [T11 integration](../images/T15/T15-T11-integration.png)

The remaining nine screenshots document the final build
and selected system-test results.

[View all T15 execution evidence](../images/T15/)

## 8. AI Tools and References

ChatGPT (OpenAI) assisted with command-line handling, module
integration, testing guidance, code review, flowchart generation
and pseudocode drafting.

diagrams.net (draw.io) was used to edit and export the flowchart.

References:

- Lecturer-provided SmartRetail P6 project brief.
- Project submission guide, Sections 2.5-2.6.
- Existing shared T04-T14 implementations.

Ly Ly is responsible for understanding, reviewing, adapting
and verifying the submitted implementation and documentation.
