# T12 - Daily report using shared processing modules

Owner: Thanh Thao. Reviewers verify this documentation against the final source.

## Scope and dependencies

`printReport(out, records, storeId, date)` prints the selected day to `out`
in the layout of section 6 of the brief and returns `true`. It returns `false`
when the store/date has no data, so the caller can stop. It does not
implement KPI formulas, CSV validation, date sorting/searching, alert rules,
alert sorting or action generation. Those responsibilities remain in T04-T11.

| Dependency | Used for |
| --- | --- |
| T07 `filterStoreDays`, `sortDaysByDate`, recursive `findDay` | Select the current record |
| T08 `compareDays` (internally T06 `calculateKPI` and T07 `previousDay`) | Current/previous KPIs and unrounded percentage-point changes |
| T10 `evaluateDay` (internally T09 checks and `sortAlerts`) | Ordered `vector<Alert>` |
| T11 `createProposedActions` | Ordered `vector<ProposedAction>` with initial PENDING status |

Input records have passed CSV validation. A missing selection prints a clear
error to `cerr` and returns `false`. A missing previous record does not prevent
the report. An unavailable conversion prints n/a and its change is omitted.
Rates and differences are formatted to two decimals; revenue is shown in
millions of VND with one decimal (71.0M VND). Alert details are printed directly
from `Alert.detail`, and action text/status directly from T11's result.

## Flowchart

One function is split across four pages. Connector A links page 1 to page 2,
B links page 2 to page 3, and C links page 3 to page 4. There is one Start;
the early path returns false and the normal path returns true.

![T12 selection and shared modules](T12-daily-kpi-report.png)
![T12 KPI values and comparison](T12-previous-comparison.png)
![T12 shared alert output](T12-alerts.png)
![T12 action output](T12-actions.png)

[Editable four-page source](T12-daily-kpi-report.drawio).
Every PNG contains the same editable source and is exported at 200%.

## Pseudocode

```text
FUNCTION printReport(out, records, storeId, date) RETURNS bool
    days <- filterStoreDays(records, storeId)
    CALL sortDaysByDate(days)
    currentIndex <- findDay(days, date, 0, SIZE(days) - 1)
    IF currentIndex = -1 THEN
        PRINT no-data error TO cerr
        RETURN false
    END IF
    current <- reference to days[currentIndex]
    comparison <- compareDays(days, currentIndex)
    alerts <- evaluateDay(current)
    actions <- createProposedActions(alerts)

    PRINT "DAILY STORE REPORT - " storeId date, dashed line
    PRINT visitors and orders
    IF comparison.currentKPI.conversionValid THEN
        convText <- current conversion with two decimals
    ELSE
        convText <- "n/a"
    END IF
    revText <- revenue / 1,000,000 with one decimal + "M VND"

    IF NOT comparison.hasPrevious THEN
        PRINT Conversion (convText), Revenue (revText), Target and Stock-out lines
        PRINT "Compared with: none (first day with data)"
    ELSE
        comparedWith <- comparison.previousDate
        IF comparison.previousKPI.conversionValid THEN
            prevConv <- previous conversion with two decimals
        ELSE
            prevConv <- "n/a"
        END IF
        prevTarget, prevStock <- previous target achievement and stockouts
        IF comparison.conversionChangeValid THEN
            convChange <- "up"/"down" |conversionChangePts| "pts" (or "no change")
        ELSE
            convChange omitted
        END IF
        PRINT Conversion convText "(previous " prevConv convChange ")"
        PRINT Revenue revText
        PRINT Target "(previous " prevTarget, up/down |targetChangePts| "pts)"
        PRINT Stock-out "(previous " prevStock ")"
        PRINT "Compared with: " comparedWith
    END IF

    PRINT ALERTS heading
    IF alerts is empty THEN
        PRINT "No alerts"
    END IF
    FOR EACH alert IN alerts
        PRINT [HIGH] or [MEDIUM], alert.type and alert.detail
    END FOR

    PRINT RECOMMENDED ACTIONS / Approval heading
    IF actions is empty THEN
        PRINT "No recommended actions"
    END IF
    pending <- 0
    FOR i <- 0 WHILE i < SIZE(actions), INCREMENT i
        PRINT i + 1, actions[i].action and actions[i].status
        IF actions[i].status = "PENDING" THEN pending <- pending + 1
    END FOR
    PRINT "Waiting for manager approval: " pending
    RETURN true
END FUNCTION
```

## Verification and attribution

Commands and preparation results: [report checks](../../tests/T12-T14-refactor-checks.md).
The review-only demo is outside the production entry point. CLI/T15 integration
must be completed and checked by its owner; these files do not certify M3.
ChatGPT assisted with this refactoring draft, diagrams, pseudocode and tests.
Thu Hoai assisted Thanh Thao with the integration review. Each contributor must
understand and verify the submitted work; commit authorship must reflect the
actual contributor.
