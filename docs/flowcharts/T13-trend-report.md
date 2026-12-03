# T13 - Trend Report Flowchart and Pseudocode

## 1. Flowchart

The diagram below describes the trend reporting process implemented by `printTrend()` in `src/main.cpp`.

![T13 Trend Report Flowchart](T13-trend-report.png)

The editable diagram is provided in `T13-trend-report.drawio`.

## 2. Pseudocode

```text
FUNCTION printTrend(records, storeId)

    CREATE an empty list trendRecords

    FOR each record in records
        IF record.store_id equals storeId THEN
            ADD record to trendRecords
        END IF
    END FOR

    IF trendRecords is empty THEN
        DISPLAY no-records error
        RETURN
    END IF

    SORT trendRecords by date in ascending order using bubble sort

    DISPLAY KPI TREND REPORT heading
    DISPLAY selected store ID
    DISPLAY table header and separator

    FOR each record in trendRecords

        CALCULATE conversion using calculateConversionRate(record)
        CALCULATE achievement using calculateTargetAchievement(record)

        CREATE an empty alert-code string

        IF record.stockouts > 3 THEN
            ADD H to alert-code string
        END IF

        IF conversion >= 0 AND conversion < 20.0 THEN
            ADD H to alert-code string
        END IF

        IF record.target_revenue > 0 AND achievement < 80.0 THEN
            ADD M to alert-code string
        END IF

        IF alert codes are empty THEN
            SET alert codes to "-"
        END IF

        DISPLAY record date
        IF conversion < 0 THEN
            DISPLAY conversion as N/A
        ELSE
            DISPLAY conversion percentage
        END IF

        DISPLAY target achievement percentage
        DISPLAY stockout count
        DISPLAY concatenated alert-code string without separators

    END FOR

    DISPLAY table separator
    DISPLAY total number of available days
    DISPLAY report footer

END FUNCTION
```

## 3. KPI and Alert Code Conditions

| Metric / Alert code | Calculation rule |
|---|---|
| Conversion rate | `100.0 * orders / visitors`, valid only when `visitors > 0` |
| Target achievement | `100.0 * revenue / target_revenue`, valid only when `target_revenue > 0` |
| H | `stockouts > 3` |
| H | Valid conversion rate >= 0 and < 20% |
| M | `target_revenue > 0` AND target achievement < 80% |
| No alert | Display `-` when no alert codes are generated |

## 4. Function Result

- Displays an error and returns if the selected store has no records.
- Sorts the selected store's records by date in ascending order using bubble sort.
- Displays KPI values and applicable alert codes for every available record.
- Displays conversion rate as N/A when visitors are zero.
- Generates M alert codes only when target revenue is positive.
- Displays the total number of available days.
- Does not modify the original input records.
