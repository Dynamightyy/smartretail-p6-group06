#ifndef DAILY_STORE_H
#define DAILY_STORE_H

#include <string>

struct DayRecord {
    std::string date;
    std::string store_id;
    int visitors;
    int orders;
    long long revenue;
    long long target_revenue;
    int stockouts;
};

#endif