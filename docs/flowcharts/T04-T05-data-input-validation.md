# T04–T05: Data Input & Validation

**Project:** SmartRetail P6  
**Implementation:** `src/main.cpp`  
**Implemented T04–T05 functions:** `isValidDate(date)`, `loadDailyStore(path, records)`  
**Main-program context:** `main()` and the T06 `calculateKPI()` call are shown separately below to reflect the current integrated source.

## Flowchart

- [Editable flowchart](T04-T05-data-input-validation.drawio)

![Data Input and Validation Flowchart](../images/SmartRetail_Data_Input_Validation.drawio.png)

## Pseudocode

### 1. Data structure

```text
STRUCT DayRecord
    date           : STRING
    store_id       : STRING
    visitors       : INTEGER
    orders         : INTEGER
    revenue        : LONG LONG
    target_revenue : LONG LONG
    stockouts      : INTEGER
END STRUCT
```

### 2. Date validation

```text
FUNCTION isValidDate(date) RETURNS BOOLEAN
    IF LENGTH(date) != 10 OR date[4] != '-' OR date[7] != '-' THEN
        RETURN FALSE
    END IF

    FOR i FROM 0 TO 9 DO
        IF i = 4 OR i = 7 THEN
            CONTINUE
        END IF
        IF date[i] < '0' OR date[i] > '9' THEN
            RETURN FALSE
        END IF
    END FOR

    year  <- INTEGER(SUBSTRING(date, 0, 4))
    month <- INTEGER(SUBSTRING(date, 5, 2))
    day   <- INTEGER(SUBSTRING(date, 8, 2))

    IF year < 1 OR month < 1 OR month > 12 THEN
        RETURN FALSE
    END IF

    daysInMonth <- [31, 28, 31, 30, 31, 30,
                    31, 31, 30, 31, 30, 31]

    leapYear <- (year MOD 400 = 0) OR
                ((year MOD 4 = 0) AND (year MOD 100 != 0))

    IF leapYear THEN
        daysInMonth[1] <- 29
    END IF

    RETURN (day >= 1 AND day <= daysInMonth[month - 1])
END FUNCTION
```

### 3. Load and validate CSV data

**T04–T05 implementation mapping:** T04 reads the CSV and stores valid `DayRecord` objects. T05 validation is implemented directly inside `loadDailyStore()` (with the helper `isValidDate()`). There is **no standalone `validateRecord()` function** in the merged C++ source. The `validateRecord()` name in the original README task plan was a proposed decomposition, not an implemented function; the task table should be aligned with the final source.

**CSV format assumption (P6 brief, Section 3):** The input contains one header followed by plain CSV records, and **fields contain no commas**. Hence a row with seven fields has exactly six comma delimiters. `loadDailyStore()` deliberately uses this restricted format and **does not claim to support comma-containing quoted CSV fields**. This matches the lecturer's P6 input contract; it is not a general-purpose CSV parser.

```text
FUNCTION loadDailyStore(path, records) RETURNS BOOLEAN
    OPEN input file AT path
    IF file cannot be opened THEN
        PRINT ERROR "Cannot open file" WITH path
        RETURN FALSE
    END IF

    IF reading first line INTO line fails THEN
        PRINT ERROR "Empty CSV file"
        RETURN FALSE
    END IF

    expectedHeader <-
        "date,store_id,visitors,orders,revenue,target_revenue,stockout_products"

    IF line != expectedHeader THEN
        PRINT ERROR "Invalid CSV header"
        RETURN FALSE
    END IF

    lineNumber <- 1

    WHILE reading next line INTO line succeeds DO
        lineNumber <- lineNumber + 1
        commaCount <- COUNT occurrences of ',' in line

        IF commaCount != 6 THEN
            PRINT WARNING "Invalid column count" WITH lineNumber
            CONTINUE TO NEXT LINE
        END IF

        CREATE string stream ss FROM line
        READ date, store_id FROM ss USING ',' AS DELIMITER

        IF date IS EMPTY OR store_id IS EMPTY THEN
            PRINT WARNING "Empty date or store_id" WITH lineNumber
            CONTINUE TO NEXT LINE
        END IF

        IF NOT isValidDate(date) THEN
            PRINT WARNING "Invalid date" WITH lineNumber
            CONTINUE TO NEXT LINE
        END IF

        READ visitors, orders, revenue, target_revenue, stockouts
             AS STRINGS FROM ss USING ',' AS DELIMITER

        PARSE visitors AS INTEGER visitorsNumber
        IF parse fails OR visitorsNumber < 0
           OR a non-whitespace character remains THEN
            PRINT WARNING "Invalid visitors" WITH lineNumber
            CONTINUE TO NEXT LINE
        END IF

        PARSE orders AS INTEGER ordersNumber
        IF parse fails OR ordersNumber < 0
           OR a non-whitespace character remains THEN
            PRINT WARNING "Invalid orders" WITH lineNumber
            CONTINUE TO NEXT LINE
        END IF

        PARSE revenue AS LONG LONG revenueNumber
        IF parse fails OR revenueNumber < 0
           OR a non-whitespace character remains THEN
            PRINT WARNING "Invalid revenue" WITH lineNumber
            CONTINUE TO NEXT LINE
        END IF

        PARSE target_revenue AS LONG LONG targetRevenueNumber
        IF parse fails OR targetRevenueNumber <= 0
           OR a non-whitespace character remains THEN
            PRINT WARNING "Invalid target_revenue" WITH lineNumber
            CONTINUE TO NEXT LINE
        END IF

        PARSE stockouts AS INTEGER stockoutsNumber
        IF parse fails OR stockoutsNumber < 0
           OR a non-whitespace character remains THEN
            PRINT WARNING "Invalid stockouts" WITH lineNumber
            CONTINUE TO NEXT LINE
        END IF

        CREATE DayRecord record
        record.date           <- date
        record.store_id       <- store_id
        record.visitors       <- visitorsNumber
        record.orders         <- ordersNumber
        record.revenue        <- revenueNumber
        record.target_revenue <- targetRevenueNumber
        record.stockouts      <- stockoutsNumber

        APPEND record TO records
    END WHILE

    RETURN TRUE
END FUNCTION
```

### 4. Main program (current source, after T06 integration)

This section is **integration context**, not an additional T04–T05 function. It reflects the `main()` and `calculateKPI()` implementation already merged into `src/main.cpp`. T06 owns the KPI calculation. The final command-line/report integration is a separate T15 task.

```text
BEGIN MAIN
    CREATE empty VECTOR<DayRecord> records

    IF NOT loadDailyStore("data/sample/daily_store.csv", records) THEN
        RETURN 1
    END IF

    PRINT "Total records: " + SIZE(records)

    SET floating-point output to FIXED
    SET decimal precision to 2

    FOR EACH d IN records DO
        kpi <- calculateKPI(d)

        PRINT "Date: " + d.date
              + " | Store: " + d.store_id

        IF kpi.conversionValid THEN
            PRINT "Conversion: " + kpi.conversion + "%"
        ELSE
            PRINT "Conversion: n/a"
        END IF

        PRINT "Target achievement: "
              + kpi.targetAchievement + "%"
    END FOR

    RETURN 0
END MAIN
```

**T06 compatibility check:** `calculateKPI(const DayRecord& d)` returns `KPIResult` with `conversion`, `conversionValid`, and `targetAchievement`, exactly the fields used above. When `visitors = 0`, `conversionValid` is false and `main()` prints `n/a`.

## Validation behavior

- Failure to open the CSV, read its header, or match the expected header stops loading and returns `false`.
- Invalid data rows produce a warning with the source line number and are skipped; the loader continues to the next line.
- Accepted rows are appended to `records` as `DayRecord` objects.
- After reaching end of file, the loader returns `true`, even if zero rows were accepted, provided the file opened and its header was valid.
