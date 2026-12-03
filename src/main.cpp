#include "data_loader.h"

#include <iostream>
#include <vector>
#include <string>

int main(int argc, char* argv[]) {
    std::vector<DayRecord> records;

    // Use the dataset directory provided by the user.
    // Default to data/sample if no argument is provided.
    std::string dataPath = (argc > 1) ? argv[1] : "data/sample";

    // Construct the CSV file path.
    std::string filePath = dataPath + "/daily_store.csv";

    if (!loadDailyStore(filePath, records)) {
        return 1;
    }

    std::cout << "Total records: " << records.size() << "\n";
    std::cout << "CSV reading test completed!\n";

    return 0;
}