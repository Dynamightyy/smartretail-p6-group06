# T22 - Overall project flow

Documentation owner: Thu Hoai. Integration owner/reviewer: Ly Ly.

## Scope and source checkpoint

This diagram documents the integrated production entry point
`int main(int argc, char* argv[])`, rather than a planned design.

Source checked: [main commit d6255f3](https://github.com/Dynamightyy/smartretail-p6-group06/blob/d6255f3c7a3d1c09d3bb255d435cc6f1d762f62c/src/main.cpp),
merged through [PR #33](https://github.com/Dynamightyy/smartretail-p6-group06/pull/33).
The diagram and pseudocode use the actual function names, variables,
condition boundaries, call order and return paths of that snapshot.

Detailed core algorithms: [T22-core-alerts.md](T22-core-alerts.md).
T15 implementation documentation: [T15-main-integration.md](T15-main-integration.md).

## Overall flowchart

![T22 overall program flow](T22-main-flow.png)

Editable source: [T22-main-flow.drawio](T22-main-flow.drawio),
page `main-overall`.

The diagram uses a white background, black text, black borders and black
arrows. The PNG is rendered at 200% and contains its editable draw.io
diagram. The layout was adapted from the reviewed T15 diagram in PR #33.

## Pseudocode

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
        static_cast<int>(storeDays.size()) - 1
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

## Responsibility boundaries and dependencies

| Called by main | Responsibility |
| --- | --- |
| `loadDailyStore(filePath, records)` | Read the CSV and reject invalid rows with numbered warnings |
| `filterStoreDays(records, storeId)` | Select records of one store |
| `sortDaysByDate(storeDays)` | Sort valid dates in ascending order |
| `findDay(storeDays, selectedDate, 0, static_cast<int>(storeDays.size()) - 1)` | Recursively find the selected date |
| `printReport(cout, records, storeId, selectedDate)` | Print daily KPIs, previous-day comparisons, alerts and proposed actions |
| `printTrend(cout, records, storeId)` | Print every available date of the selected store |
| `calculateSummary(records, storeId)` | Compute HIGH days, lowest valid conversion and longest alert streak |
| `printSummary(cout, summary)` | Print the computed summary |

`main()` delegates reporting internals. It does not separately call
`calculateKPI()`, `compareDays()`, `evaluateDay()` or
`createProposedActions()` before `printReport()`.
The reporting functions reuse these shared modules internally.
The T22 core document describes `evaluateDay()` and `sortAlerts()`;
T11 assigns `PENDING` to separate `ProposedAction` records.

## Checked contracts

- The data path is `dataFolder + "/daily_store.csv"`.
- Without a store argument, `storeId = "S001"`.
- Without a date argument, the selected date is the latest available date
  after filtering the selected store and sorting its records.
- Empty data/store checks happen before `storeDays.back()`.
- Missing files, unusable data, unavailable stores/dates and invalid
  argument counts return 1. Successful execution returns 0.
- `printReport()` and `printTrend()` return values are checked.
- The previous day is the previous available record of the same store.
- Zero visitors produce conversion `n/a`; Low Conversion is not generated.
- A HIGH/HIGH tie preserves Inventory before Low Conversion.
- Proposed actions remain `PENDING`; no automatic approval occurs.
- SUMMARY ignores invalid conversion values and counts consecutive available
  records with at least one alert. Equal maxima keep the earliest streak.

## Verification and evidence boundaries

The document and diagram were compared with the exact source checkpoint
above. The source blob is `5582c01c9af86491ec1d723ca0d2c19fe05a76bb`.

The T15 build/system-run evidence is documented in
[T15 main integration](T15-main-integration.md).
Historical T09-T11 checks and their execution log remain in
[T22 core verification](T22-core-alerts.md).
The additional T06 fixture has a separate
[final CLI check and actual-output log](../../tests/T06-final-cli.md).

Official mandatory TC01-TC07 Actual/Status records belong in
[tests/test_cases.md](../../tests/test_cases.md) under T18.
This documentation update does not claim that an unmerged T18 PR, the
slides, or the final submission tag are complete.

If the production source changes after the checkpoint, recheck this
diagram, pseudocode and the relevant execution cases before submission.

## References and AI assistance

- Lecturer-provided P6 project brief and submission guide sections 2.5-2.6.
- Integrated T15 source and the reviewed diagram from PR #33.
- ChatGPT assisted with source comparison, adapting the diagram layout,
  producing the black-and-white draw.io/PNG files and updating pseudocode
  and documentation. The PNG was rendered programmatically from the same
  diagram structure with the editable draw.io XML embedded.
- Thu Hoai must review, understand and reproduce the relevant checks before
  committing the adapted documentation. The T15 implementation remains
  Ly Ly's contribution.
