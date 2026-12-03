# T14 – Summary Report Flowchart and Pseudocode

## 1. Flowchart

The diagram below describes the summary calculation and printing process implemented by `calculateSummary()` and `printSummary()` in `src/report.cpp`.

![T14 Summary Report Flowchart](T14-summary-report.png)

The editable diagram is provided in `T14-summary-report.drawio`.

## 2. Pseudocode

```text
FUNCTION calculateSummary(records, storeId)

    CREATE an empty StoreSummary

    FILTER records belonging to storeId

    IF no records are found THEN
        RETURN the empty summary
    END IF

    SORT selected records by date in ascending order

    SET totalDays to the number of selected records

    INITIALIZE highAlertDays to 0
    INITIALIZE lowest valid conversion tracking
    INITIALIZE longest alert streak tracking

    FOR each record in selected records

        IF stockouts > 3 OR
           (visitors > 0 AND conversion rate < 20) THEN
            INCREMENT highAlertDays
        END IF

        IF visitors > 0 THEN
            CALCULATE conversion rate

            IF no lowest conversion has been recorded OR
               conversion rate is lower than the current lowest THEN
                UPDATE lowest conversion and its date
            END IF
        END IF

        CHECK whether the record has any alert:
            stockouts > 3 OR
            (visitors > 0 AND conversion rate < 20) OR
            target achievement < 80

        IF the record has an alert THEN
            INCREMENT current alert streak

            IF current streak is longer than longest streak THEN
                UPDATE longest streak length
                UPDATE streak start and end dates
            END IF
        ELSE
            RESET current alert streak
        END IF

    END FOR

    RETURN the completed StoreSummary

END FUNCTION


FUNCTION printSummary(summary, storeId)

    DISPLAY summary heading for storeId

    DISPLAY highAlertDays and totalDays

    IF a valid conversion rate exists THEN
        DISPLAY lowest conversion rate and its date
    ELSE
        DISPLAY that no valid conversion rate is available
    END IF

    IF longestAlertStreak > 0 THEN
        DISPLAY longest alert streak and its start/end dates
    ELSE
        DISPLAY that no alert streak exists
    END IF

END FUNCTION
```

## 3. Summary Metrics

| Metric | Calculation rule |
|---|---|
| HIGH-alert days | Count records with stockouts > 3 or valid conversion rate < 20% |
| Lowest conversion | Minimum conversion rate among records with visitors > 0 |
| Longest alert streak | Longest consecutive sequence of available records with at least one alert |
| Alert conditions | INV: stockouts > 3; CONV: valid conversion < 20%; SALES: achievement < 80% |

## 4. Function Result

- Returns summary statistics for the selected store.
- Excludes records with zero visitors when calculating the lowest conversion rate.
- Counts a day as HIGH-alert if it has at least one HIGH alert.
- Calculates streaks using consecutive available records in date order.
- Keeps the earliest occurrence when multiple lowest conversion rates or longest streaks are tied.
- Displays the summary through `printSummary()`.
