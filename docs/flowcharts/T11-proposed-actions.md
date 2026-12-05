# T11: Proposed Actions Generation (`createProposedActions`)

## Input & Output

- **Input:** `alerts` (`const vector<Alert>&`) — list of triggered alerts for the selected day, already ordered by severity (`HIGH` before `MEDIUM`) and rule order.
- **Output:** `vector<ProposedAction>` — one recommended action per alert in the same order, each initialized with `status = "PENDING"`.

## Flowchart

![T11 createProposedActions](T11-proposed-actions.drawio.png)

- Editable source: [T11-proposed-actions.drawio](T11-proposed-actions.drawio)

## Pseudocode

```text
FUNCTION createProposedActions(alerts)
    DECLARE actions as empty vector<ProposedAction>

    FOR EACH alert IN alerts DO
        DECLARE item as ProposedAction
        SET item.severity = alert.severity
        SET item.type = alert.type
        SET item.detail = alert.detail
        SET item.action = alert.action
        SET item.status = "PENDING"
        APPEND item TO actions
    END FOR

    RETURN actions
END FUNCTION
```
