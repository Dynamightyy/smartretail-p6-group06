# T12 - Daily report using shared processing modules

Owner: Thanh Thao. Reviewers verify this documentation against the final source.

## Scope and dependencies

`printReport(records, storeId, date)` prints the selected day. It does not
implement KPI formulas, CSV validation, date sorting/searching, alert rules,
alert sorting or action generation. Those responsibilities remain in T04-T11.

| Dependency | Used for |
| --- | --- |
| T07 `filterStoreDays`, `sortDaysByDate`, recursive `findDay` | Select the current record |
| T08 `compareDays` (internally T06 `calculateKPI` and T07 `previousDay`) | Current/previous KPIs and unrounded percentage-point changes |
| T10 `evaluateDay` (internally T09 checks and `sortAlerts`) | Ordered `vector<Alert>` |
| T11 `createProposedActions` | Ordered `vector<ProposedAction>` with initial PENDING status |

Input records have passed CSV validation. A missing selection prints a clear
error and returns. A missing previous record does not prevent the report.
An unavailable conversion or conversion difference prints N/A. Rates and
differences are formatted to two decimals. Alert details are printed directly
from `Alert.detail`, and action text/status directly from T11's result.

## Flowchart

One function is split across four pages. Connector A links page 1 to page 2,
B links page 2 to page 3, and C links page 3 to page 4. There is one Start;
early and normal return paths both return void.

![T12 selection and shared modules](T12-daily-kpi-report.png)
![T12 KPI values and comparison](T12-previous-comparison.png)
![T12 shared alert output](T12-alerts.png)
![T12 action output](T12-actions.png)

[Editable four-page source](T12-daily-kpi-report.drawio).
Every PNG contains the same editable source and is exported at 200%.

## Pseudocode

```text
FUNCTION printReport(records, storeId, date)
    days <- filterStoreDays(records, storeId)
    CALL sortDaysByDate(days)
    currentIndex <- findDay(days, date, 0, SIZE(days) - 1)
    IF currentIndex = -1 THEN
        PRINT no-data error
        RETURN
    END IF
    currentRecord <- reference to days[currentIndex]
    comparison <- compareDays(days, currentIndex)
    alerts <- evaluateDay(currentRecord)
    actions <- createProposedActions(alerts)

    PRINT heading, storeId, date, visitors and orders
    IF comparison.currentKPI.conversionValid THEN
        PRINT current conversion to two decimals
    ELSE
        PRINT conversion as N/A
    END IF
    PRINT revenue, current target achievement and current stockouts

    IF NOT comparison.hasPrevious THEN
        PRINT no previous available record
    ELSE
        PRINT comparison.previousDate
        IF comparison.previousKPI.conversionValid THEN
            PRINT previous conversion to two decimals
        ELSE
            PRINT previous conversion as N/A
        END IF
        PRINT previous target achievement and previous stockouts
        IF comparison.conversionChangeValid THEN
            PRINT comparison.conversionChangePts
        ELSE
            PRINT conversion change as N/A
        END IF
        PRINT comparison.targetChangePts
    END IF

    PRINT ALERTS heading
    IF alerts is empty THEN
        PRINT no alerts
    ELSE
        FOR EACH alert IN alerts
            PRINT severity label, alert.type and alert.detail
        END FOR
    END IF

    PRINT RECOMMENDED ACTIONS heading
    IF actions is empty THEN
        PRINT no recommended actions
    ELSE
        FOR i <- 0 WHILE i < SIZE(actions), INCREMENT i
            PRINT i + 1, actions[i].action and actions[i].status
        END FOR
    END IF
    PRINT pending-action count = SIZE(actions)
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
