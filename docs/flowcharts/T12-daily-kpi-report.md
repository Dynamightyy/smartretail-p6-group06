# T12 - Daily KPI Report Flowchart and Pseudocode

## 1. Flowchart

The diagram below describes the daily KPI reporting process implemented by `printReport()` in `src/main.cpp`.

![T12 Daily KPI Report Flowchart](T12-daily-kpi-report.png)

The editable diagram is provided in `T12-daily-kpi-report.drawio`.

## 2. Pseudocode

```text
FUNCTION printReport(records, storeId, date)

    FIND the record matching storeId and date

    IF no matching record exists THEN
        DISPLAY record-not-found error
        RETURN
    END IF

    FIND the most recent available record:
        - belonging to the same storeId
        - having a date earlier than the selected date

    CALCULATE conversion using calculateConversionRate(currentRecord)
    CALCULATE achievement using calculateTargetAchievement(currentRecord)

    DISPLAY daily KPI report

    IF conversion < 0 THEN
        DISPLAY conversion rate as N/A
    ELSE
        DISPLAY conversion rate
    END IF

    DISPLAY target achievement and stockout products

    IF a previous available record exists THEN

    CALCULATE previous conversion rate
    CALCULATE previous target achievement

    DISPLAY previous date
    DISPLAY previous conversion rate
    DISPLAY previous target achievement
    DISPLAY previous stockout products

    IF current and previous conversion rates are valid THEN
        CALCULATE conversion rate change in percentage points
        DISPLAY conversion rate change
    ELSE
        DISPLAY conversion rate change as N/A
    END IF

    CALCULATE target achievement change in percentage points
    DISPLAY target achievement change

ELSE
    DISPLAY that no previous available record exists
END IF


    CREATE an empty alert list

    IF stockouts > 3 THEN
        ADD a HIGH inventory alert
        SET proposed action to check and restock shelves
    END IF

    IF conversion >= 0 AND conversion < 20.0 THEN
        ADD a HIGH conversion alert
        SET proposed action to review customer engagement
    END IF

    IF target_revenue > 0 AND achievement < 80.0 THEN
        ADD a MEDIUM sales alert
        SET proposed action to add staff support
    END IF

    SORT alerts by priority using bubble sort
        HIGH alerts before MEDIUM alerts
        Preserve the original order for equal priorities

   DISPLAY ALERTS

IF alert list is empty THEN
    DISPLAY that no alerts exist
ELSE
    FOR each alert in the sorted list
        DISPLAY alert severity and name
        DISPLAY alert details
    END FOR
END IF

DISPLAY RECOMMENDED ACTIONS

IF alert list is empty THEN
    DISPLAY that no recommended actions exist
ELSE
    FOR each alert in the sorted list
        DISPLAY proposed action
        DISPLAY status as PENDING
    END FOR
END IF

DISPLAY number of pending actions

END FUNCTION
```

## 3. KPI and Alert Conditions

| Metric / Alert | Calculation rule |
|---|---|
| Conversion rate | `100.0 * orders / visitors`, valid only when `visitors > 0` |
| Target achievement | `100.0 * revenue / target_revenue`, valid only when `target_revenue > 0` |
| Inventory alert | `stockouts > 3`, HIGH |
| Conversion alert | Valid conversion rate < 20%, HIGH |
| Sales alert | `target_revenue > 0` AND target achievement < 80%, MEDIUM |

## 4. Function Result

- Displays an error and returns if the requested store and date cannot be found.
- Displays daily KPIs and comparisons with the most recent previous available record for the same store.
- Displays conversion rate as N/A when visitors are zero.
- Generates alerts only when their corresponding conditions are satisfied.
- Displays alerts in priority order, with HIGH alerts before MEDIUM alerts.
- Preserves the input records without modifying them.
