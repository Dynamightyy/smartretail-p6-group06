# T12 - Daily report using shared processing modules

Owner: Thanh Thao. Documentation checked against PR #17 commit
`ee38ada0a44605fd54b35504e2c25a6904e7f734` on 2026-12-06.
This revision changes documentation only; the C++ source is unchanged.

## Scope and dependencies

`bool printReport(ostream& out, const vector<DayRecord>& records,
const string& storeId, const string& date)` prints to `out` and returns true.
A missing store/date prints an error to `cerr` and returns false.

| Dependency | Responsibility |
| --- | --- |
| T07 `filterStoreDays`, `sortDaysByDate`, recursive `findDay` | Select the current record |
| T08 `compareDays` | Return current/previous KPIs, stockouts and changes; internally reuses T06 and T07 |
| T10 `evaluateDay` | Obtain ordered alerts from T09 and the shared stable sort |
| T11 `createProposedActions` | Obtain the proposed actions and their statuses |
| T12 `formatRate` and `formatChange` | Return formatted strings for the output expressions |

The source variable holding the comparison result is `cmp`. The source has
no `comparison`, `convText`, `revText`, `prevConv` or `comparedWith` local
variables; the diagrams and pseudocode below do not introduce them.

## Flowchart

One function is split across four pages. A connects page 1 to page 2,
B connects page 2 to page 3, and C connects page 3 to page 4.
Only page 1 has a Start. The error path returns false; the normal path
returns true after restoring the output stream's right alignment.

![T12 select the day and obtain shared results](T12-daily-kpi-report.png)
![T12 print KPI lines using cmp](T12-previous-comparison.png)
![T12 display the shared alerts](T12-alerts.png)
![T12 display actions and count PENDING statuses](T12-actions.png)

[Editable four-page source](T12-daily-kpi-report.drawio).
All four PNGs are at 200% relative to their editable pages and contain the
same complete editable source. They are kept beside this Markdown file.
Process, decision, input/output, subprocess, connector and terminator shapes
follow submission guide section 2.6. Each decision has Yes/No exits.

## Pseudocode

```text
FUNCTION printReport(out, records, storeId, date) RETURNS bool
    days <- filterStoreDays(records, storeId)
    CALL sortDaysByDate(days)
    currentIndex <- findDay(days, date, 0, INTEGER(SIZE(days)) - 1)
    IF currentIndex = -1 THEN
        PRINT no-data error TO cerr
        RETURN false
    END IF

    current <- reference to days[currentIndex]
    cmp <- compareDays(days, currentIndex)
    alerts <- evaluateDay(current)
    actions <- createProposedActions(alerts)

    SET out TO fixed, precision 2, left alignment
    PRINT heading, dashed line, current.visitors and current.orders TO out

    PRINT Conversion Rate label AND
          formatRate(cmp.currentKPI.conversionValid,
                     cmp.currentKPI.conversion) TO out
    IF cmp.hasPrevious THEN
        PRINT formatChange(cmp.previousKPI.conversionValid,
                           cmp.previousKPI.conversion,
                           cmp.conversionChangeValid,
                           cmp.conversionChangePts) TO out
    END IF
    PRINT newline TO out

    SET out precision TO 1
    PRINT Revenue label, current.revenue / 1000000.0 AND "M VND" TO out
    SET out precision TO 2

    PRINT Target Achievement label AND
          formatRate(true, cmp.currentKPI.targetAchievement) TO out
    IF cmp.hasPrevious THEN
        PRINT formatChange(true, cmp.previousKPI.targetAchievement,
                           true, cmp.targetChangePts) TO out
    END IF
    PRINT newline TO out

    PRINT Stock-out Products label AND current.stockouts TO out
    IF cmp.hasPrevious THEN
        PRINT "(previous ", cmp.previousStockouts, ")" TO out
    END IF
    PRINT newline TO out

    PRINT Compared with label TO out
    IF cmp.hasPrevious THEN
        PRINT cmp.previousDate TO out
    ELSE
        PRINT "none (first day with data)" TO out
    END IF
    PRINT newline TO out

    PRINT ALERTS heading TO out
    IF alerts is empty THEN
        PRINT "No alerts" TO out
    END IF
    FOR EACH alert IN alerts
        PRINT (IF alert.severity = 3 THEN "[HIGH]" ELSE "[MEDIUM]"),
              alert.type AND alert.detail TO out
    END FOR

    PRINT RECOMMENDED ACTIONS / Approval heading TO out
    IF actions is empty THEN
        PRINT "No recommended actions" TO out
    END IF
    pending <- 0
    FOR i <- 0 WHILE i < SIZE(actions), INCREMENT i
        PRINT i + 1, actions[i].action AND actions[i].status TO out
        IF actions[i].status = "PENDING" THEN
            INCREMENT pending
        END IF
    END FOR
    PRINT "Waiting for manager approval: ", pending, newline TO out
    SET out TO right alignment
    RETURN true
END FUNCTION
```

## Formatting and counter contracts

- `formatRate(valid, value)` returns `n/a` when invalid; otherwise a rate
  with two decimal places and `%`.
- `formatChange(previousValid, previous, changeValid, change)` formats the
  previous rate through `formatRate`. It adds a change only when changeValid
  is true: no change for `-0.005 < change < 0.005`, up for a positive change,
  and down with the magnitude for a negative change. These internals remain
  inside the helper and are not recomputed by the caller's flowchart.
- The page-2 `cmp.hasPrevious` branches are kept at the actual output points,
  following Conversion, Revenue, Target, Stock-out and Compared-with order.
- `pending` is initialized even when actions is empty. Every action is
  printed, but the counter increases only when its status equals PENDING.
  The printed count is `pending`, not `actions.size()`.

## Verification and attribution

The diagram text, helper arguments, return paths and pending loop were
checked against the named source commit. Existing code and report tests
are unchanged by this documentation-only correction.

Commands and prior execution evidence:
[report checks](../../tests/T12-T14-refactor-checks.md).
The report demo does not certify production CLI/T15 or group M3 completion.
ChatGPT assisted with correcting the T12 diagrams and pseudocode against
the current C++ source. Contributors remain responsible for reviewing,
understanding and verifying the submitted work.
