# T14 - Summary Report Flowchart and Pseudocode

## 1. Flowcharts

The diagrams below describe the summary calculation and printing processes implemented by `calculateSummary()` and `printSummary()` in `src/main.cpp`.

### 1.1. calculateSummary()

![T14 Calculate Summary Flowchart](T14-calculate-summary.png)

### 1.2. printSummary()

![T14 Print Summary Flowchart](T14-print-summary.png)

The editable diagrams are provided in `T14-summary-report.drawio`, which contains two pages: `calculateSummary` and `printSummary`.

## 2. Pseudocode

```text
FUNCTION calculateSummary(records, storeId)

    CREATE an empty StoreSummary

    FILTER records into storeRecords
        WHERE record.store_id = storeId

    SORT storeRecords by date in ascending order

    SET summary.totalDays = SIZE(storeRecords)

    INITIALIZE currentStreak = 0
    INITIALIZE currentStartDate = ""

    FOR each record in storeRecords

        CALCULATE conversion using calculateConversionRate(record)
        CALCULATE achievement using calculateTargetAchievement(record)

        SET hasHighAlert to FALSE

        IF record.stockouts > 3 OR
           (conversion >= 0 AND conversion < 20.0) THEN
            SET hasHighAlert to TRUE
        END IF

        IF hasHighAlert THEN
            INCREMENT summary.highAlertDays
        END IF

        IF conversion >= 0 THEN

            IF no valid lowest conversion has been recorded OR
               conversion < summary.lowestConversion THEN

                SET summary.hasValidConversion = TRUE
                UPDATE summary.lowestConversion
                UPDATE summary.lowestConversionDate

            END IF

        END IF

        SET hasAlert to FALSE

        IF record.stockouts > 3 OR
           (conversion >= 0 AND conversion < 20.0) OR
           (record.target_revenue > 0 AND achievement < 80.0) THEN

            SET hasAlert to TRUE

        END IF

        IF hasAlert THEN

            IF currentStreak = 0 THEN
                SET currentStartDate = record.date
            END IF

            INCREMENT currentStreak

            IF currentStreak > summary.longestAlertStreak THEN
                UPDATE summary.longestAlertStreak
                UPDATE summary.streakStartDate
                UPDATE summary.streakEndDate
            END IF

        ELSE

            RESET currentStreak = 0
            RESET currentStartDate = ""

        END IF

    END FOR

    RETURN summary

END FUNCTION


FUNCTION printSummary(summary, storeId)

    DISPLAY summary heading for storeId

    DISPLAY highAlertDays and totalDays

    IF summary.hasValidConversion THEN
        DISPLAY lowest conversion rate and its date
    ELSE
        DISPLAY that no valid conversion rate is available
    END IF

    IF summary.longestAlertStreak > 0 THEN
        DISPLAY longest alert streak length
        DISPLAY streak start date and end date
    ELSE
        DISPLAY that no alert streak exists
    END IF

END FUNCTION
```

## 3. Summary Metrics

| Metric | Calculation rule |
|---|---|
| HIGH-alert days | Count records with stockouts > 3 or valid conversion rate < 20% |
| Lowest conversion | Minimum valid conversion rate among records with visitors > 0 |
| Longest alert streak | Longest consecutive sequence of available records with at least one alert |
| INV alert | stockouts > 3 |
| CONV alert | Valid conversion rate < 20% |
| SALES alert | target_revenue > 0 AND target achievement < 80% |

## 4. Function Result

- `calculateSummary()` returns summary statistics for the selected store.
- Records with zero visitors are excluded when calculating the lowest conversion rate.
- A day is counted as HIGH-alert if it has at least one HIGH alert.
- SALES alerts are evaluated only when target revenue is positive.
- Alert streaks are calculated using consecutive available records in ascending date order.
- The earliest occurrence is kept when multiple lowest conversion rates or longest streaks are tied.
- `printSummary()` displays the summary statistics separately; `calculateSummary()` does not call `printSummary()`.
