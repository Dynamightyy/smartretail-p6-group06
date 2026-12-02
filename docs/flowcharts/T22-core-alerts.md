# T22 - Core alert-generation flowcharts and pseudocode

Documentation owner: Thu Hoai. Related implementation task: T10 (Bich Thuy).

Overall project flow: [T22-main-flow.md](T22-main-flow.md).
Together, the overall flow and the two detailed core diagrams document T22.

This document describes the two pages of SmartRetail_P6_Flowchart.drawio.
It is the design for the core alert engine, rather than the overall main
program. Before submission, the reviewer must check the field names,
function calls and conditions against the team's C++ implementation.

## Input and output

Input: one validated DayRecord d. Invalid CSV rows are rejected by the
input module before evaluateDay is called. In particular, target_revenue
must be greater than zero; visitors may be zero.

Output: a list of alerts sorted by descending severity. HIGH = 3 and
MEDIUM = 2. Equal-severity alerts keep their original rule order.
Every alert has one proposed action whose initial status is PENDING.

## evaluateDay flowchart

![Flowchart for evaluateDay](T22-evaluate-day.png.drawio.png)

Editable source: [SmartRetail_P6_Flowchart.drawio](SmartRetail_P6_Flowchart.drawio),
page evaluateDay.

### Pseudocode

```text
FUNCTION evaluateDay(d)
    alerts <- empty list
    alert <- empty Alert

    IF d.stockouts > 3 THEN
        alert.severity <- 3
        alert.type <- "Inventory Issue"
        alert.action <- "Check and restock shelves"
        alert.status <- "PENDING"
        APPEND a copy of alert TO alerts
    END IF

    IF d.visitors > 0 THEN
        conversion <- 100.0 * d.orders / d.visitors
        IF conversion < 20.0 THEN
            alert.severity <- 3
            alert.type <- "Low Conversion"
            alert.action <- "Review customer engagement"
            alert.status <- "PENDING"
            APPEND a copy of alert TO alerts
        END IF
    END IF

    IF d.target_revenue > 0 THEN
        targetAchievement <- 100.0 * d.revenue / d.target_revenue
        IF targetAchievement < 80.0 THEN
            alert.severity <- 2
            alert.type <- "Sales Below Target"
            alert.action <- "Add staff support"
            alert.status <- "PENDING"
            APPEND a copy of alert TO alerts
        END IF
    END IF

    CALL sortAlerts(alerts)
    RETURN alerts
END FUNCTION
```

When visitors = 0, evaluateDay skips the conversion calculation and the
Low Conversion rule. The report module displays conversion as n/a.

A row with target_revenue = 0 must be rejected by the CSV input module;
the defensive check above is not a replacement for input validation.

## sortAlerts flowchart

![Flowchart for sortAlerts](T22-sort-alerts.png.drawio.png)

Editable source: [SmartRetail_P6_Flowchart.drawio](SmartRetail_P6_Flowchart.drawio),
page sortAlerts.

### Pseudocode

```text
FUNCTION sortAlerts(alerts BY REFERENCE)
    n <- number of alerts, as a signed integer
    i <- 0

    WHILE i < n - 1
        j <- 0

        WHILE j < n - 1 - i
            IF alerts[j].severity < alerts[j + 1].severity THEN
                temp <- alerts[j]
                alerts[j] <- alerts[j + 1]
                alerts[j + 1] <- temp
            END IF
            j <- j + 1
        END WHILE

        i <- i + 1
    END WHILE

    RETURN
END FUNCTION
```

Equal severities are never swapped, preserving the original rule order.
An empty list or a list with one alert is returned unchanged.

## Implementation alignment status

Design review only: the pseudocode and editable core diagrams agree on the
rule order, strict thresholds, visitors = 0 handling, and stable descending
bubble sort. At the time of this revision, the inspected main branch does
not contain evaluateDay or sortAlerts, so final implementation alignment
has not been verified.

Before final approval, record the implementation PR or commit and compare
function signatures, Alert fields, severity representation, action/status
ownership, and the location of the sortAlerts call. Update the pseudocode,
draw.io pages and exported PNGs together if the implementation differs.

## References and AI assistance

- Lecturer-provided P6 project brief, sections 4 and 5.
- Lecturer-provided submission guide, sections 2.5, 2.6 and 3.
- ChatGPT assisted with drafting the flowcharts and this pseudocode.
  The team is responsible for reviewing and revising them to match the
  final C++ implementation.

