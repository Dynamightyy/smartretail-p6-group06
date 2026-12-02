
#include "data_loader.h"

#include <iostream>
#include <vector>

int main() {
    std::vector<DayRecord> records;

    if (!loadDailyStore("data/sample/daily_store.csv", records)) {
        return 1;
    }

    std::cout << "Total records: " << records.size() << "\n";
    std::cout << "CSV reading test completed!\n";

    return 0;
}
