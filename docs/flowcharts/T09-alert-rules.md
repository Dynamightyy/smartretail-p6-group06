# T09: Alert Rule Checks (`checkInventory`, `checkConversion`, `checkTarget`)

Input: `d` (`DayRecord`), `alert` (`Alert` passed by reference).  
Output: `true` if the rule triggers and `alert` is populated; `false` otherwise.

## Flowcharts

### 1. `checkInventory(d, alert)`
![Flowchart checkInventory](T09-checkInventory.drawio.png)

### 2. `checkConversion(d, alert)`
![Flowchart checkConversion](T09-checkConversion.drawio.png)

### 3. `checkTarget(d, alert)`
![Flowchart checkTarget](T09-checkTarget.drawio.png)

## Pseudocode

### `checkInventory(d, alert)`
```text
IF d.stockouts <= 3 THEN
    RETURN false
END IF
SET alert.severity = 3
SET alert.type = "Inventory Issue"
SET alert.detail = to_string(d.stockouts) + " products out of stock"
SET alert.action = "Check and restock shelves"
RETURN true
```

### `checkConversion(d, alert)`
```text
IF d.visitors <= 0 THEN
    RETURN false
END IF
SET conversion = (REAL(d.orders) / d.visitors) * 100.0
IF conversion >= 20.0 THEN
    RETURN false
END IF
SET alert.severity = 3
SET alert.type = "Low Conversion"
SET alert.detail = format(conversion, 2) + "% < threshold 20%"
SET alert.action = "Review customer engagement"
RETURN true
```

### `checkTarget(d, alert)`
```text
IF d.target_revenue <= 0 THEN
    RETURN false
END IF
SET achievement = (REAL(d.revenue) / d.target_revenue) * 100.0
IF achievement >= 80.0 THEN
    RETURN false
END IF
SET alert.severity = 2
SET alert.type = "Sales Below Target"
SET alert.detail = format(achievement, 2) + "% < threshold 80%"
SET alert.action = "Add staff support"
RETURN true
```
