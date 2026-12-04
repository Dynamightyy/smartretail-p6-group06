# T22 - Core alert-generation flowcharts and pseudocode

Documentation owner: Thu Hoai. Implementation owner: Bich Thuy (T09/T10).

Overall project flow: [T22-main-flow.md](T22-main-flow.md).

## Verified implementation and scope

This revision documents the actual core implementation in:

- [PR #18 - T09 alert checks](https://github.com/Dynamightyy/smartretail-p6-group06/pull/18),
  commit `035896a1925a361a2adc2a263fc8eedad3142e4c`.
- [PR #19 - T10 evaluateDay and sortAlerts](https://github.com/Dynamightyy/smartretail-p6-group06/pull/19),
  commit `f7d9edd3759b697e2b6343636cf6abfe9f97c40e`.

The T09 helpers are included in the checked T10 branch. The core diagrams
and pseudocode below have been compared with that source. The overall
main program and future T11 proposed-action/status integration remain
subject to a separate integration review.

## Input, output and ownership

Input: one validated `DayRecord d`, with non-negative input metrics and
`target_revenue > 0`. A valid record may have `visitors = 0`. Invalid CSV
rows are rejected by the input module before the core is called.

`evaluateDay` returns `vector<Alert>`. Each Alert in the checked source has:

| Field | Meaning |
| --- | --- |
| `severity` | Integer: HIGH = 3, MEDIUM = 2 |
| `type` | Alert name |
| `detail` | Rule-specific explanation |
| `action` | Suggested action text |

**There is no `Alert.status` field in the checked implementation.** T09
populates the suggested action text; T10 collects and sorts alerts. The
project's initial `PENDING` action status belongs to the later
proposed-action/report integration and is not assigned by these functions.

## evaluateDay flowchart

![Flowchart for evaluateDay](T22-evaluate-day.png.drawio.png)

Editable source: [SmartRetail_P6_Flowchart.drawio](SmartRetail_P6_Flowchart.drawio),
page `evaluateDay`.

The subprocess boxes call the T09 helper functions. Their internals belong
in the T09 flowchart documentation accompanying PR #18.

### Pseudocode

```text
FUNCTION evaluateDay(d)
    alerts <- empty list of Alert
    DECLARE Alert temp

    IF checkInventory(d, temp) THEN
        APPEND a copy of temp TO alerts
    END IF

    IF checkConversion(d, temp) THEN
        APPEND a copy of temp TO alerts
    END IF

    IF checkTarget(d, temp) THEN
        APPEND a copy of temp TO alerts
    END IF

    CALL sortAlerts(alerts)
    RETURN alerts
END FUNCTION
```

### Helper contracts from T09

| Helper | Returns false when | Alert populated when true |
| --- | --- | --- |
| `checkInventory(d, temp)` | `d.stockouts <= 3` | HIGH, Inventory Issue; action Check and restock shelves |
| `checkConversion(d, temp)` | `d.visitors <= 0`, or conversion `>= 20.0` | HIGH, Low Conversion; action Review customer engagement |
| `checkTarget(d, temp)` | `d.target_revenue <= 0`, or achievement `>= 80.0` | MEDIUM, Sales Below Target; action Add staff support |

Conversion is `(double(d.orders) / d.visitors) * 100.0`. Achievement is
`(double(d.revenue) / d.target_revenue) * 100.0`, evaluated only after the
respective denominator guard. Rules are independent, so a false result
does not skip the remaining helper calls.

The successful helpers set `detail` as follows:

- Inventory: the stockout count followed by ` products out of stock`.
- Conversion: the rate with two decimal places, followed by
  `% < threshold 20%`.
- Target: the achievement with two decimal places, followed by
  `% < threshold 80%`.

When a helper returns false, `evaluateDay` does not append `temp` for that
rule. When true, the helper has populated the fields before the copy is
appended. In particular, no uninitialized severity is read.

The denominator guards are defensive; they do not replace CSV validation.
Conversion `n/a` is displayed by the reporting layer, not by `evaluateDay`.

## sortAlerts flowchart

![Flowchart for sortAlerts](T22-sort-alerts.png.drawio.png)

Editable source: [SmartRetail_P6_Flowchart.drawio](SmartRetail_P6_Flowchart.drawio),
page `sortAlerts`.

### Pseudocode

```text
FUNCTION sortAlerts(alerts BY REFERENCE)
    n <- number of alerts, converted to a signed integer

    FOR pass <- 0 WHILE pass < n - 1, INCREMENT pass
        swapped <- false

        FOR i <- 0 WHILE i < n - 1 - pass, INCREMENT i
            IF alerts[i].severity < alerts[i + 1].severity THEN
                temp <- alerts[i]
                alerts[i] <- alerts[i + 1]
                alerts[i + 1] <- temp
                swapped <- true
            END IF
        END FOR

        IF NOT swapped THEN
            BREAK the outer loop
        END IF
    END FOR

    RETURN
END FUNCTION
```

The strict `<` comparison places HIGH before MEDIUM and never swaps equal
severities. Rule order is therefore stable. `swapped` implements the early
exit found in the C++ source. Empty and singleton vectors are unchanged.

## Verification evidence

Independent reviewer checks used the exact source at the commits above,
compiled with g++ 14.2, C++17, `-Wall -Wextra`. The checked production file
compiled without warnings. Temporary review probes called the functions;
the production `main()` itself still only exercises the CSV loader.

| Check | Observed result |
| --- | --- |
| Thresholds: stockouts 3, conversion 20%, achievement 80% | Corresponding rules return false |
| Successful helper fields, detail and action strings | Match the source contracts |
| visitors = 0 | No Low Conversion; other rules still evaluated |
| target_revenue <= 0 | Defensive target helper returns false |
| Sample 2026-08-21 | Inventory HIGH, Conversion HIGH, Sales MEDIUM, in order |
| Other sample dates | No alerts |
| Sorting empty and singleton vectors | Unchanged, no failure |
| Mixed severities with tied HIGH and MEDIUM alerts | Descending severity; each tie retains input order |
| All equal severities | Original order preserved |
| Full lecturer dataset | 89 valid records; loader rejects the two known invalid rows |

PR #18 review probes: 13 checks passed. PR #19 probes: 21 checks passed,
including the T09 checks. This is verification of the named commits, not
certification of later revisions or the complete integrated application.

## References and AI assistance

- Lecturer-provided P6 project brief and submission guide, especially
  submission guide sections 2.5 and 2.6.
- The T09 and T10 source commits linked above.
- ChatGPT assisted with drafting and revising these diagrams, pseudocode
  and documentation, including alignment with the implementation.
  Thu Hoai and the team remain responsible for reviewing the submission.
