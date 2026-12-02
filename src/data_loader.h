#ifndef DATA_LOADER_H
#define DATA_LOADER_H

#include "daily_store.h"
#include <string>
#include <vector>
bool isValidDate(const std::string& date);
bool loadDailyStore(
    const std::string& filePath,
    std::vector<DayRecord>& records
);

#endif