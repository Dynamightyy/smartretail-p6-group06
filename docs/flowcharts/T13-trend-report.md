# T13 – Trend Report Flowchart and Pseudocode

## 1. Flowchart

The diagram below describes the trend reporting process implemented by `printTrend()` in `src/report.cpp`.

![T13 Trend Report Flowchart](T13-trend-report.png)

The editable diagram is provided in `T13-trend-report.drawio`.

## 2. Pseudocode

```text
FUNCTION printTrend(records, storeId)

    CREATE an empty list for selected store records

    FOR each record in records
        IF record.store_id equals storeId THEN
            ADD record to selected store records
        END IF
    END FOR

    IF selected store records is empty THEN
        DISPLAY no-records error
        RETURN
    END IF

    SORT selected store records by date in ascending order

    DISPLAY TREND table header

    FOR each record in selected store records

        IF visitors > 0 THEN
            CALCULATE conversion rate = orders / visitors * 100
        ELSE
            SET conversion rate to N/A
        END IF

        CALCULATE target achievement =
            revenue / target_revenue * 100

        CREATE an empty alert-code list

        IF stockouts > 3 THEN
            ADD INV to alert-code list
        END IF

        IF visitors > 0 AND conversion rate < 20 THEN
            ADD CONV to alert-code list
        END IF

        IF target achievement < 80 THEN
            ADD SALES to alert-code list
        END IF

        DISPLAY date, conversion rate,
            target achievement, stockouts and alert codes

    END FOR

END FUNCTION
```

## 3. Alert Code Conditions

| Alert code | Condition |
|---|---|
| INV | Stockout products > 3 |
| CONV | Visitors > 0 and conversion rate < 20% |
| SALES | Target achievement < 80% |

## 4. Function Result

- Displays an error if the selected store has no records.
- Sorts the selected store's records by date in ascending order.
- Displays KPI values and applicable alert codes for every available record.
- Displays conversion rate as N/A when visitors equal zero.
- Does not modify the original input records.
