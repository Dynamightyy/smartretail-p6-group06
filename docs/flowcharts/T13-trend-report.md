# T13 - Trend report using shared processing modules

Owner: Thanh Thao. Input: validated records and storeId. Output: one row per
available day of the selected store, ordered by ascending date.

`printTrend` reuses T07 filtering/sorting, T06 KPI calculation, and T10 alert
evaluation. It does not duplicate formulas, alert thresholds or sorting code.
Severity values returned by the shared alert module are mapped to H (3) or
M (2); this is presentation of existing results, not alert generation.

## Flowchart

![T13 shared-module trend](T13-trend-report.png)
[Editable source](T13-trend-report.drawio). PNG includes the editable source
at 200% resolution.

## Pseudocode

```text
FUNCTION printTrend(out, records, storeId) RETURNS bool
    days <- filterStoreDays(records, storeId)
    CALL sortDaysByDate(days)
    IF days is empty THEN
        PRINT no-data error TO cerr
        RETURN false
    END IF
    PRINT "TREND - " storeId " (" SIZE(days) " days)" and column headings
    FOR EACH day IN days
        kpi <- calculateKPI(day)
        alerts <- evaluateDay(day)
        codes <- empty string
        FOR EACH alert IN alerts
            APPEND (alert.severity = 3 ? H : M) TO codes
        END FOR
        IF codes is empty THEN codes <- "-"
        PRINT day.date
        IF kpi.conversionValid THEN
            PRINT conversion with two decimals
        ELSE
            PRINT conversion as n/a
        END IF
        PRINT target achievement, day.stockouts and codes
    END FOR
    RETURN true
END FUNCTION
```

The shared alert list already has stable severity/rule order. Therefore the
sample row on 2026-08-21 prints HHM. A zero-visitor day has n/a conversion;
the shared module decides whether its other alert rules trigger. The input
records are not changed.

Checks: [report tests](../../tests/T12-T14-refactor-checks.md).
ChatGPT assisted with the refactoring draft, diagram, pseudocode and tests.
Contributors must review, understand and verify the submitted work.
