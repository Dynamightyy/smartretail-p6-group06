# T08 - Compare with the previous available store day

Owner: Thu Hoai. Reviewer: Thanh Thao.

## Scope and dependencies

Production type `DayComparison` and function `compareDays()` are added to
`src/main.cpp`. T08 uses T06 `KPIResult` / `calculateKPI()` and T07
`previousDay()`. T07 filtering, date sorting and recursive search select
the current index before comparison. Input data must already be validated.

The function computes results and does not print or modify records. CLI
selection and defaults belong to T15; presentation belongs to T12. The
current production entry point is kept unchanged in this task.

## Contract

```cpp
DayComparison compareDays(const vector<DayRecord>& storeDays,
                          int currentIndex);
```

- `storeDays`: validated records for one store in ascending date order,
  as returned by `filterStoreDays()` followed by `sortDaysByDate()`.
- `currentIndex`: the index returned by `findDay()`; -1 means not found.
- Daily input is assumed to contain one record per store/date, as in the
  supplied datasets. No calendar-day subtraction is used.
- Valid records have nonnegative counts/revenue and positive target revenue.
  The existing CSV loader rejects invalid records before T08 is called.

## Result fields and interpretation

| Field | Meaning |
| --- | --- |
| `currentFound` | Whether the selected index is valid |
| `hasPrevious` | Whether a previous available record exists |
| `currentDate`, `previousDate` | Dates used in the comparison |
| `currentKPI`, `previousKPI` | Unrounded T06 results, including `conversionValid` |
| `currentStockouts`, `previousStockouts` | Counts needed for the daily report |
| `conversionChangeValid` | Both days have a defined conversion rate |
| `conversionChangePts` | Current conversion minus previous conversion, in percentage points |
| `targetChangePts` | Current target achievement minus previous target achievement, in percentage points |

Check flags before reading a result as available data. Numeric defaults of
0.0 are placeholders when the corresponding comparison is unavailable.
They must not be printed as a valid zero change.

| State | Required presentation by the caller |
| --- | --- |
| `currentFound == false` | Selected store/date has no data; do not print a comparison |
| Current found, `hasPrevious == false` | Print current KPIs and indicate that no previous available record exists |
| Previous exists, `conversionChangeValid == false` | Conversion difference is `n/a`; target achievement difference remains available |
| Previous exists, conversion valid | Print both signed differences; zero means no change |

## Flowchart

![T08 compareDays flowchart](T08-compare-days.drawio.png)

[Editable draw.io source](T08-compare-days.drawio). The PNG also contains
the editable diagram. Decisions have Yes/No exits and match the C++ guards.

## Pseudocode

```text
FUNCTION compareDays(storeDays, currentIndex) RETURNS DayComparison
    result <- default DayComparison

    IF currentIndex < 0 OR currentIndex >= SIZE(storeDays) THEN
        RETURN result
    END IF

    current <- reference to storeDays[currentIndex]
    result.currentFound <- true
    result.currentDate <- current.date
    result.currentStockouts <- current.stockouts
    result.currentKPI <- calculateKPI(current)

    previousIndex <- previousDay(storeDays, currentIndex)
    IF previousIndex = -1 THEN
        RETURN result
    END IF

    previous <- reference to storeDays[previousIndex]
    result.hasPrevious <- true
    result.previousDate <- previous.date
    result.previousStockouts <- previous.stockouts
    result.previousKPI <- calculateKPI(previous)

    result.targetChangePts <-
        result.currentKPI.targetAchievement -
        result.previousKPI.targetAchievement

    IF result.currentKPI.conversionValid AND
       result.previousKPI.conversionValid THEN
        result.conversionChangeValid <- true
        result.conversionChangePts <-
            result.currentKPI.conversion - result.previousKPI.conversion
    END IF

    RETURN result
END FUNCTION
```

The comparison is O(1) after T07 has selected and ordered the store records.
T08 introduces no search/sort duplicate, pointer variable, custom class,
exception or library sorting function.

## Arithmetic and presentation

Differences are percentage points, not relative percentage change. Keep
full `double` precision through subtraction. Use `fixed` and
`setprecision(2)` only when printing.

For S001 on 2026-08-21 versus 2026-08-20:

- Conversion: `27 / 180 * 100 - 31 / 150 * 100` = -5.666666... points,
  displayed as **-5.67 pts**, or **down 5.67 pts**.
- Target achievement: `71.00 - 82.50` = **-11.50 pts**, or down 11.50 pts.
- Stockouts: **5**, previous **3**.

Here the formulas describe real-number arithmetic; C++ calculation is
performed by the existing T06 function with `100.0`.

If either day's visitors are zero, its conversion is undefined and the
conversion difference is `n/a`. Positive visitors with zero orders produce
a valid conversion of 0%, which must remain eligible for comparison.

## Integration example for T15/T12

```cpp
vector<DayRecord> storeDays = filterStoreDays(records, storeId);
sortDaysByDate(storeDays);
int currentIndex = findDay(storeDays, selectedDate, 0,
                           static_cast<int>(storeDays.size()) - 1);
DayComparison comparison = compareDays(storeDays, currentIndex);
```

The printing code checks the flags above and uses `previousDate`,
`previousKPI` and `previousStockouts` as well as the differences. The
existing reporting feature branch has its own comparison code; its owner
can consume this shared result when integration is agreed. This task does
not redefine `printReport()` or take over T15.

## Reproducible checks

- [T08 test driver](../../tests/T08-compare-days-test.cpp)
- [T08 cases, commands and preparation results](../../tests/T08-tests.md)
- [Focused sample comparison demo](../../tests/T08-comparison-demo.cpp)

## AI assistance

ChatGPT assisted with the T08 design, implementation draft, pseudocode,
editable diagram and tests. Thu Hoai is responsible for understanding,
reviewing, adapting and verifying the submitted work. Assistant preparation
results and the author's local evidence are identified separately.
