# T06 - KPI Calculation

## Function

`KPIResult calculateKPI(const DayRecord& d)`

## Input and preconditions

One validated DayRecord:
- visitors and orders >= 0.
- revenue >= 0.
- target_revenue > 0.

Invalid records are rejected by the CSV loader before this function
is called.

## Output

A KPIResult containing:
- conversion: conversion rate in percent.
- targetAchievement: target achievement in percent.
- conversionValid: whether conversion is defined.

If visitors = 0, conversionValid is false. The stored conversion
value remains 0.0 as a placeholder; the report displays n/a.

If visitors > 0 and orders = 0, conversion is valid and equals 0%.

## Flowchart

![T06 KPI calculation](../images/T06-kpi.png)

Editable source: [T06-kpi.drawio](T06-kpi.drawio)

## Pseudocode

```text
FUNCTION calculateKPI(d)
    result.conversion ← 0.0
    result.targetAchievement ← 0.0
    result.conversionValid ← FALSE

    IF d.visitors > 0 THEN
        result.conversion ← 100.0 × d.orders / d.visitors
        result.conversionValid ← TRUE
    END IF

    result.targetAchievement ←
        100.0 × d.revenue / d.target_revenue

    RETURN result
END FUNCTION
```

## Verification and reproducibility

Reproducible test cases and execution commands are documented in
[tests/test_cases.md](../../tests/test_cases.md).

The persistent test data is available in
[the T06 KPI fixture](../../tests/fixtures/t06/data/sample/daily_store.csv).

The fixture contains the three sample records and two additional
boundary cases: zero visitors, and positive visitors with zero orders.

The current main() reads data/sample/daily_store.csv relative to its
working directory. Running it from tests/fixtures/t06 selects the
fixture without modifying lecturer-provided data.

Actual results and Pass/Fail status are recorded in tests/test_cases.md
after execution on the team's machine.
