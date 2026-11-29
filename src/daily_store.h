// src/daily_store.h
#ifndef DAILY_STORE_H
#define DAILY_STORE_H

#include <string>

struct DailyStore {
    std::string date;
    std::string store_id;
    int visitors;
    int orders;
    long long revenue;
    long long target_revenue;
    int stockout_products;
};

#endif