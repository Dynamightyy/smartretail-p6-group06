# T12 – Daily KPI Report Flowchart and Pseudocode

## 1. Flowchart

The diagram below describes the daily KPI reporting process implemented by `printReport()` in `src/report.cpp`.

![T12 Daily KPI Report Flowchart](T12-daily-kpi-report.png)

The editable diagram should be saved as `T12-daily-kpi-report.drawio`.

## 2. Pseudocode

```text
FUNCTION printReport(records, storeId, date)

    FIND the record matching storeId and date

    IF no matching record exists THEN
        DISPLAY record-not-found error
        RETURN
    END IF

    FIND the latest available record:
        - belonging to the same storeId
        - having a date earlier than the selected date

    CALCULATE the selected day's KPIs:
        - conversion rate = orders / visitors * 100
        - target achievement = revenue / target_revenue * 100
        - stockout product count

    DISPLAY the selected day's KPI report

    IF a previous available record exists THEN
        CALCULATE its conversion rate and target achievement
        COMPARE the selected day's KPIs with the previous record
        DISPLAY the KPI comparisons
    ELSE
        DISPLAY that no previous available record exists
    END IF

    CREATE an empty alert list

    IF stockouts > 3 THEN
        ADD a HIGH inventory alert with its proposed action
    END IF

    IF visitors > 0 AND conversion rate < 20 THEN
        ADD a HIGH conversion alert with its proposed action
    END IF

    IF target achievement < 80 THEN
        ADD a MEDIUM sales alert with its proposed action
    END IF

    SORT alerts by priority, with higher-priority alerts first

    FOR each alert in the sorted alert list
        DISPLAY alert severity, description and proposed action
        DISPLAY alert status as PENDING
    END FOR

END FUNCTION
```

## 3. Alert Conditions

| Alert type | Condition | Severity |
|---|---|---|
| Inventory | Stockout products > 3 | HIGH |
| Conversion | Visitors > 0 and conversion rate < 20% | HIGH |
| Sales | Target achievement < 80% | MEDIUM |

## 4. Function Result

- Displays an error and returns if the requested store and date cannot be found.
- Displays daily KPIs and comparisons with the previous available record when one exists.
- Displays applicable alerts and their proposed actions in priority order.
- Does not modify the input records.


