# T14 - Summary using shared KPI and alert results

Owner: Thanh Thao. `calculateSummary(records, storeId)` returns StoreSummary.
`printSummary(out, summary)` prints that result. Validated input records
are filtered and sorted through T07. T06 calculates each KPI; T10 evaluates
the alerts for each day. No formulas or alert thresholds are repeated here.

## Flowcharts

calculateSummary spans two pages. Connector S continues from the statistics
page to the streak page; connector N returns to the outer range-for loop.

![T14 daily statistics](T14-calculate-summary.png)
![T14 alert streak](T14-alert-streak.png)
![T14 summary output](T14-print-summary.png)

[Editable three-page source](T14-summary-report.drawio). Each PNG includes
the full editable source at 200% resolution.

## Pseudocode

```text
FUNCTION calculateSummary(records, storeId) RETURNS StoreSummary
    summary <- default StoreSummary
    days <- filterStoreDays(records, storeId)
    CALL sortDaysByDate(days)
    summary.totalDays <- SIZE(days)
    currentStreak <- 0
    currentStartDate <- empty

    FOR EACH day IN days
        kpi <- calculateKPI(day)
        alerts <- evaluateDay(day)
        hasHighAlert <- false
        FOR EACH alert IN alerts
            IF alert.severity = 3 THEN hasHighAlert <- true
        END FOR
        IF hasHighAlert THEN INCREMENT summary.highAlertDays

        IF kpi.conversionValid AND
           (NOT summary.hasValidConversion OR
            kpi.conversion < summary.lowestConversion) THEN
            summary.hasValidConversion <- true
            summary.lowestConversion <- kpi.conversion
            summary.lowestConversionDate <- day.date
        END IF

        IF alerts is not empty THEN
            IF currentStreak = 0 THEN currentStartDate <- day.date
            INCREMENT currentStreak
            IF currentStreak > summary.longestAlertStreak THEN
                summary.longestAlertStreak <- currentStreak
                summary.streakStartDate <- currentStartDate
                summary.streakEndDate <- day.date
            END IF
        ELSE
            currentStreak <- 0
            CLEAR currentStartDate
        END IF
    END FOR
    RETURN summary
END FUNCTION

FUNCTION printSummary(out, summary)
    PRINT SUMMARY heading
    PRINT "Days with HIGH alerts: " highAlertDays "/" totalDays
    IF summary.hasValidConversion THEN
        PRINT "Lowest conversion: " lowestConversionDate " (" lowestConversion "%)"
    ELSE
        PRINT "Lowest conversion: n/a"
    END IF
    PRINT "Longest alert streak: " longestAlertStreak " days"
    IF longestAlertStreak > 0 THEN
        PRINT " (" streakStartDate " -> " streakEndDate ")"
    END IF
END FUNCTION
```

HIGH-alert days are counted once per day, even if two HIGH alerts trigger.
The longest streak includes any day whose shared alert list is nonempty,
including MEDIUM-only days. Missing calendar dates do not break consecutive
available records. Sorting and strict `<` / `>` updates preserve the earliest
date/run on ties. Invalid conversion is excluded from the minimum.

Checks: [report tests](../../tests/T12-T14-refactor-checks.md).
ChatGPT assisted with the refactoring draft, diagrams, pseudocode and tests.
Contributors must review, understand and verify the submitted work.
