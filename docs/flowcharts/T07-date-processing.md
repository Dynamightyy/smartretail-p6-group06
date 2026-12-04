# T07 - Store filtering and date processing

Owner: Thu Hoai. Reviewer: Ly Ly.

## Scope

Production functions are added to `src/main.cpp`, alongside the existing
DayRecord and T06 code. This task provides filtering, manual date sorting,
recursive date lookup and the previous available date. CLI defaults and
error-message coordination belong to T15; KPI comparisons belong to T08.
The existing temporary main is preserved. The T07 test driver calls these
functions directly until main integration is completed.

## Contracts

| Function | Input | Output and preconditions |
| --- | --- | --- |
| `filterStoreDays(records, storeId)` | Validated records, potentially interleaved stores and unsorted dates | A new vector containing only the selected store; an unknown store produces an empty vector |
| `sortDaysByDate(days)` | A vector of validated date records | Sorts the vector in place by ascending YYYY-MM-DD date; manual stable bubble sort |
| `findDay(days, date, left, right)` | One store's sorted vector and requested date | Index of an exact match, otherwise -1; initial bounds are 0 and `static_cast<int>(days.size()) - 1` |
| `previousDay(days, currentIndex)` | One store's sorted vector and selected index | `currentIndex - 1` for a valid nonfirst index; otherwise -1 |

Dates have already passed calendar validation. Lexicographic comparison of
fixed-width YYYY-MM-DD strings therefore follows chronological order.
Use signed search bounds so an empty vector has initial right = -1.
The caller must filter by store and sort before searching or requesting
the previous day. A missing requested date is not silently replaced by
another date. Missing calendar dates do not prevent using the earlier
available record. The caller checks returned indices before subscripting.

## 1. filterStoreDays

![T07 filterStoreDays](T07-filterStoreDays.drawio.png)

```text
FUNCTION filterStoreDays(records, storeId)
    result <- empty vector of DayRecord
    FOR EACH record IN records
        IF record.store_id = storeId THEN
            APPEND a copy of record TO result
        END IF
    END FOR
    RETURN result
END FUNCTION
```

The input vector is not changed.

## 2. sortDaysByDate

![T07 sortDaysByDate](T07-sortDaysByDate.drawio.png)

```text
FUNCTION sortDaysByDate(days BY REFERENCE)
    n <- number of records, converted to a signed integer
    FOR pass <- 0 WHILE pass < n - 1, INCREMENT pass
        swapped <- false
        FOR i <- 0 WHILE i < n - 1 - pass, INCREMENT i
            IF days[i].date > days[i + 1].date THEN
                temp <- days[i]
                days[i] <- days[i + 1]
                days[i + 1] <- temp
                swapped <- true
            END IF
        END FOR
        IF NOT swapped THEN
            BREAK the outer loop
        END IF
    END FOR
    RETURN
END FUNCTION
```

Equal dates are not swapped. Empty and singleton vectors remain unchanged.
Worst-case time is O(n squared); early exit handles already sorted input
in O(n). No library sorting function is used.

## 3. findDay - recursive binary search

![T07 findDay](T07-findDay.drawio.png)

```text
FUNCTION findDay(days, date, left, right)
    IF left > right THEN
        RETURN -1
    END IF
    mid <- left + (right - left) DIV 2
    IF days[mid].date = date THEN
        RETURN mid
    END IF
    IF date < days[mid].date THEN
        RETURN findDay(days, date, left, mid - 1)
    END IF
    RETURN findDay(days, date, mid + 1, right)
END FUNCTION
```

DIV denotes integer division. Each recursive call searches a smaller range;
left > right is the terminating not-found case. Time and recursive stack
depth are O(log n) for nonempty input.

## 4. previousDay

![T07 previousDay](T07-previousDay.drawio.png)

```text
FUNCTION previousDay(days, currentIndex)
    IF currentIndex <= 0 OR currentIndex >= number of days THEN
        RETURN -1
    END IF
    RETURN currentIndex - 1
END FUNCTION
```

The preceding element is the previous available date because the vector
has already been filtered to one store and sorted. This function does not
subtract one calendar day. It takes O(1) time.

## Editable diagrams

[T07-date-processing.drawio](T07-date-processing.drawio) contains one page
for each of the four functions. Each PNG corresponds to its named page.

## Verification

Run the committed driver in
[tests/T07-date-processing-test.cpp](../../tests/T07-date-processing-test.cpp).
Commands, cases and preparation-run results are recorded in
[tests/T07-tests.md](../../tests/T07-tests.md).

## AI assistance

ChatGPT assisted with drafting the T07 functions, diagrams, pseudocode,
tests and documentation. Thu Hoai is responsible for reviewing, explaining,
running and revising the submitted work.
