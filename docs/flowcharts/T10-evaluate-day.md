# T10: Day Evaluation & Alert Sorting (`evaluateDay`, `sortAlerts`)

## Input & Output

- **`evaluateDay(d)`**
  - **Input:** `d` (`DayRecord`) — daily store metrics (`date`, `store_id`, `visitors`, `orders`, `revenue`, `target_revenue`, `stockouts`).
  - **Output:** `vector<Alert>` — list of triggered alerts for the day, sorted by descending `severity` (`HIGH = 3` before `MEDIUM = 2`).
- **`sortAlerts(alerts)`**
  - **Input:** `alerts` (`vector<Alert>` passed by reference) — unsorted list of triggered alerts.
  - **Output:** None (`void`) — sorts `alerts` in-place in descending order of `severity` while preserving relative order for equal severity.

## Flowcharts

### 1. `evaluateDay(d)`
![Flowchart evaluateDay](T10-evaluateDay.drawio.png)

### 2. `sortAlerts(alerts)`
![Flowchart sortAlerts](T10-sortAlerts.drawio.png)

## Pseudocode

### `evaluateDay(d)`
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

### `sortAlerts(alerts)`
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
