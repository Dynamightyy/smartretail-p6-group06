# T10: Day Evaluation & Alert Sorting (`evaluateDay`, `sortAlerts`)

- `evaluateDay(d)`: Evaluates inventory, conversion, and target alert rules independently in fixed order, collects triggered alerts, and sorts them by descending severity.
- `sortAlerts(alerts)`: Performs an in-place stable descending bubble sort by `severity` with a `swapped` early-exit optimization.

## Flowcharts

### 1. `evaluateDay(d)`
![Flowchart evaluateDay](T10-evaluateDay.drawio.png)

### 2. `sortAlerts(alerts)`
![Flowchart sortAlerts](T10-sortAlerts.drawio.png)

## Pseudocode

### evaluateDay(d)
```text
DECLARE alerts as empty vector<Alert>
DECLARE temp as Alert

IF checkInventory(d, temp) == true THEN
    alerts.push_back(temp)
END IF

IF checkConversion(d, temp) == true THEN
    alerts.push_back(temp)
END IF

IF checkTarget(d, temp) == true THEN
    alerts.push_back(temp)
END IF

CALL sortAlerts(alerts)
RETURN alerts
```

### sortAlerts(alerts)
```text
SET n = alerts.size()
FOR pass = 0 TO n - 2 DO
    SET swapped = false
    FOR i = 0 TO n - 2 - pass DO
        IF alerts[i].severity < alerts[i + 1].severity THEN
            SWAP alerts[i] AND alerts[i + 1]
            SET swapped = true
        END IF
    END FOR
    IF !swapped THEN
        BREAK
    END IF
END FOR
```
