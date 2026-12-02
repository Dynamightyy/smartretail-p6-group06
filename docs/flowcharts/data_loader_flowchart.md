# Data Loader Flowchart and Pseudocode

## 1. Flowchart

The diagram below describes the CSV loading process implemented by `loadDailyStore()` in `src/data_loader.cpp`.

![Data Loader Flowchart](data_loader_flowchart.png)

The editable diagram is provided in `data_loader_flowchart.drawio`. Open it with [draw.io](https://app.diagrams.net/) to view or edit the shapes and connectors.

## 2. Pseudocode

```text
FUNCTION loadDailyStore(filePath, records)

    CLEAR records

    OPEN the CSV file

    IF the file cannot be opened THEN
        DISPLAY file-open error
        RETURN false
    END IF

    READ the first line

    IF no first line exists THEN
        DISPLAY empty-file error
        RETURN false
    END IF

    REMOVE UTF-8 BOM from the header if present

    IF the header does not exactly match the expected
       seven column names in the required order THEN
        DISPLAY invalid-header error
        RETURN false
    END IF

    SET lineNumber to 1

    WHILE another line can be read
        INCREMENT lineNumber

        IF the trimmed line is empty THEN
            DISPLAY invalid-row warning with lineNumber
            SKIP this row
            CONTINUE
        END IF

        SPLIT the CSV line into fields
        (quoted fields and escaped double quotes are supported)

        VALIDATE the row using parseRecord:
            - exactly 7 fields
            - valid YYYY-MM-DD calendar date
            - non-empty store_id
            - visitors, orders, revenue, target_revenue,
              and stockouts are valid integers
            - visitors, orders, revenue, and stockouts are non-negative
            - target_revenue is greater than zero
            - visitors, orders, and stockouts fit in int range

        IF validation fails THEN
            DISPLAY invalid-row warning with lineNumber
            SKIP this row
            CONTINUE
        END IF

        CREATE and populate a DayRecord
        APPEND the DayRecord to records
    END WHILE

    IF records contains no valid records THEN
        DISPLAY no-valid-records error
        RETURN false
    END IF

    RETURN true

END FUNCTION
```

## 3. Validation Details

| Field / check | Validation rule |
|---|---|
| CSV header | Must match `date,store_id,visitors,orders,revenue,target_revenue,stockout_products` in the exact order |
| Number of fields | Exactly 7 |
| Date | Valid `YYYY-MM-DD` calendar date, including leap-year validation |
| Store ID | Must not be empty |
| Visitors | Integer from 0 to 2,147,483,647 |
| Orders | Integer from 0 to 2,147,483,647 |
| Revenue | Integer greater than or equal to 0 |
| Target revenue | Integer greater than 0 |
| Stockouts | Integer from 0 to 2,147,483,647 |
| Blank or invalid row | Warning is displayed and the row is skipped |

## 4. Function Result

- Returns `false` if the file cannot be opened, the file is empty, the header is invalid, or no valid records are loaded.
- Returns `true` when at least one valid `DayRecord` has been loaded into `records`.
