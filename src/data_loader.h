#ifndef DATA_LOADER_H
#define DATA_LOADER_H

#include "daily_store.h"
#include <string>
#include <vector>
bool isValidDate(const std::string& date);
bool loadDailyStoreCSV(
    const std::string& filePath,
    std::vector<DailyStore>& records
);

#endif