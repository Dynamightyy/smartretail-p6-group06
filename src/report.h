#ifndef REPORT_H
#define REPORT_H

#include "daily_store.h"
#include <string>
#include <vector>

// T14: Summary data structure
struct StoreSummary {
    int highAlertDays = 0;
    int totalDays = 0;

    bool hasValidConversion = false;
    double lowestConversion = 0.0;
    std::string lowestConversionDate;

    int longestAlertStreak = 0;
    std::string streakStartDate;
    std::string streakEndDate;
};

// T12: Daily KPI Report
void printReport(const std::vector<DayRecord>& records,
                 const std::string& storeId,
                 const std::string& date);

// T13: Trend Report
void printTrend(const std::vector<DayRecord>& records,
                const std::string& storeId);

// T14: Summary Report
StoreSummary calculateSummary(
    const std::vector<DayRecord>& records,
    const std::string& storeId
);

void printSummary(const StoreSummary& summary,
                  const std::string& storeId);

#endif
