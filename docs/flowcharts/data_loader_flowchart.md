
```mermaid
flowchart TD
    A([Start]) --> B[Clear records vector]
    B --> C[Open CSV file]
    C --> D{File opened?}

    D -- No --> E[Print file open error]
    E --> Z([Return false])

    D -- Yes --> F[Read CSV header]
    F --> G{CSV file empty?}

    G -- Yes --> H[Print empty file error]
    H --> Z

    G -- No --> I[Remove UTF-8 BOM if present]
    I --> J{Header valid?}

    J -- No --> K[Print invalid header error]
    K --> Z

    J -- Yes --> L[Read next CSV row]
    L --> M{End of file?}

    M -- No --> N{Row is empty?}
    N -- Yes --> O[Print warning and skip row]
    N -- No --> P[Split CSV row into fields]

    P --> Q[Validate and parse record]
    Q --> R{Record valid?}

    R -- No --> S[Print warning and skip row]
    R -- Yes --> T[Add DailyStore record to vector]

    O --> L
    S --> L
    T --> L

    M -- Yes --> U{Records vector empty?}
    U -- Yes --> V[Print no valid records error]
    V --> Z

    U -- No --> W[Return true]
    W --> X([End])
```
