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

## Local verification

Compilation command:

```text
g++ -std=c++17 -Wall -Wextra src/main.cpp -o p6.exe
```

| Case | Expected result | Actual result | Status |
| --- | --- | --- | --- |
| Sample: 2026-08-20 | Conversion 20.67%; target achievement 82.50% | Matches expected | Pass |
| Sample: 2026-08-21 | Conversion 15.00%; target achievement 71.00% | Matches expected | Pass |
| Sample: 2026-08-22 | Conversion 25.00%; target achievement 108.00% | Matches expected | Pass |
| Zero visitors | conversionValid is false | PASS | Pass |
| Positive visitors, zero orders | conversionValid is true; conversion is 0.0 | PASS | Pass |

The edge cases were checked using temporary in-memory records in
main(). The temporary checks were removed after verification.
Lecturer-provided CSV data was not modified.