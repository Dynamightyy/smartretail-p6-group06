## Data Loading Module

### Purpose
The data loading module reads daily store metrics
from a CSV file and stores valid records in a vector.

### Data Structure
The `DayRecord` struct contains:
- date
- store_id
- visitors
- orders
- revenue
- target_revenue
- stockouts

The CSV column corresponding to `stockouts` is named
`stockout_products`.

### Main Components
- `daily_store.h`: Defines the `DayRecord` structure.
- `data_loader.h`: Declares the CSV loading and date validation functions.
- `data_loader.cpp`: Implements CSV reading and data validation.
- `main.cpp`: Calls the CSV loading function and displays the result.

### Data Validation
The program checks:
- CSV header and column count.
- Date format and validity.
- Numeric values.
- Required field values.
- Negative revenue values.

Invalid rows are skipped with a warning.
Valid records are stored in a vector of `DayRecord`.

### CSV Loading Process
1. Open the CSV file.
2. Read and validate the header.
3. Read each data row.
4. Validate the number of columns and field values.
5. Skip invalid rows and print a warning.
6. Convert valid rows into `DayRecord` records.
7. Store valid records in the vector.
8. Return the loading result.
