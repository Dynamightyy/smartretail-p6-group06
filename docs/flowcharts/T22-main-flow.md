# T22 - Overall project flow

Documentation owner: Thu Hoai. Integration owner: Ly Ly (T15/T16).

## Scope and status

This is the planned overall program design for T22. The detailed core
alert-generation and stable sorting diagrams are in
[T22-core-alerts.md](T22-core-alerts.md).

The current main branch contains the shared T04-T11 modules and a temporary
`main()` that loads the sample CSV and prints KPI results. It does not yet implement this complete flow. This document must be
checked against the integrated C++ implementation before final submission.
The activity names below describe responsibilities, not confirmed C++
function signatures. The final argument syntax and input-file path policy
must agree with the README and the integrated main.

## Flowchart

![Overall project flow](T22-main-flow.png)

Editable source: [T22-main-flow.drawio](T22-main-flow.drawio), page main-overall.

## Pseudocode

```text
PROGRAM main
    READ command-line arguments
    APPLY default store S001 when store is omitted
    IF arguments are invalid THEN
        PRINT a clear error
        RETURN 1
    END IF

    LOAD the configured daily_store.csv
        VALIDATE each data row
        WARN with a line number and SKIP invalid data rows
    IF the file cannot be read or its header is invalid THEN
        PRINT a clear error
        RETURN 1
    END IF

    FILTER valid records for the selected store
    SORT available dates in ascending order using the team's manual algorithm
    IF no valid records remain for the selected store THEN
        PRINT a clear error
        RETURN 1
    END IF

    IF a date is supplied THEN
        selectedDate <- requested date
    ELSE
        selectedDate <- latest available date for the selected store
    END IF

    FIND the selected date using the team's date-search implementation
    IF the selected date is unavailable THEN
        PRINT a clear error
        RETURN 1
    END IF

    FIND the most recent earlier available date for the same store, if any
    CALCULATE selected-day KPIs
    GENERATE selected-day alerts using evaluateDay
        APPLY stable descending severity sorting as documented in T22-core-alerts
    PRINT daily KPIs, alerts and their PENDING proposed actions
    IF a previous available date exists THEN
        PRINT the comparison with that date
    ELSE
        PRINT that no previous-day comparison is available
    END IF

    FOR each available record of this store, in ascending date order
        CALCULATE daily KPIs
        GENERATE daily alerts with the same alert rules
        BUILD the TREND row
        UPDATE SUMMARY statistics
    END FOR
    PRINT TREND
    PRINT SUMMARY
    RETURN 0
END PROGRAM
```

## Contracts to preserve during integration

- A missing earlier date does not stop the daily report.
- Missing calendar dates are skipped when finding the previous available date.
- For visitors = 0, conversion is n/a and Low Conversion is not generated.
- Invalid rows, including target_revenue <= 0, are rejected by the loader.
- SUMMARY uses the same alert rules as the daily report and TREND; minimum
  conversion ignores n/a, and the alert streak uses consecutive available records with at least one
  HIGH or MEDIUM alert for the selected store. Equal minima use the earliest date.
- This diagram delegates function internals to their own task documents.
  It does not claim that every delegated function has already been implemented.

## Verification before final submission

- [ ] Match arguments, defaults and file path with the integrated main and README.
- [ ] Match called functions and return/error handling with the integrated code.
- [ ] Record the implementation PR or commit reviewed for the overall flow.
- [x] Core evaluateDay and sortAlerts were checked against PR #19, commit
  f7d9edd3759b697e2b6343636cf6abfe9f97c40e. See T22-core-alerts.md.
- [x] Review T11's module contract on `main` commit
  `201f3d822d1f09c666237fabac09e76a99c69a30`: PR #27 is merged;
  `createProposedActions` returns ordered `ProposedAction` records with
  `status = "PENDING"`. All three existing T11 test cases pass.
- [ ] Check the complete T11/report/CLI orchestration after T12-T15 integration.

## Core verification reference

The core alert documentation has been aligned with
[PR #19](https://github.com/Dynamightyy/smartretail-p6-group06/pull/19),
commit f7d9edd3759b697e2b6343636cf6abfe9f97c40e.
The original reference verifies the core functions on that branch. A fresh
module check on `main` commit `201f3d822d1f09c666237fabac09e76a99c69a30`
also covers the unchanged core and the merged T11 module; see
T22-core-alerts.md. The `Alert` returned by `evaluateDay` contains
severity, type, detail and action; it has no status field. T11 assigns
`PENDING` to separate `ProposedAction` records.

The overall flowchart is still a planned design. Its final function names,
variables, output order and error paths must be aligned with the integrated
T15 `main()` and the T12-T14 report module before final submission.

## AI assistance

ChatGPT assisted with drafting this overall design, diagram and pseudocode.
The team must review and revise the documentation against the project brief
and the final C++ implementation.

