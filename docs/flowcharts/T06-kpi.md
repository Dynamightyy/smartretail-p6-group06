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

![T06 KPI calculation](T06-kpi.drawio.png)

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

The integrated program receives the data directory through the CLI.
Run the persistent T06 fixture from the repository root, for example:

```powershell
.\bin\p6.exe tests/fixtures/t06/data/sample S001 2026-08-23
```

The fixture preserves the lecturer's three sample records and adds two
boundary cases: zero visitors and positive visitors with zero orders.

See [T06 final CLI checks](../../tests/T06-final-cli.md) for the five
reproduction commands, expected and independently observed results,
source checkpoint, compiler information and actual-output evidence.

These checks supplement the mandatory TC01-TC07 system tests.
The old working-directory workaround for the temporary T06 main() is
superseded by the integrated T15 command-line interface.

ChatGPT assisted with updating these reproduction instructions and
independently running the documented fixture checks. Thu Hoai remains
responsible for understanding and reproducing the submitted checks.
