
#include "report.h"

#include <iostream>
#include <iomanip>
#include <vector>
#include <string>

using namespace std;

// Calculate conversion rate
double calculateConversionRate(const DayRecord& record) {
    if (record.visitors == 0) {
        return -1.0;
    }

    return (static_cast<double>(record.orders) /
            record.visitors) * 100.0;
}

// Calculate target achievement
double calculateTargetAchievement(const DayRecord& record) {
    if (record.target_revenue <= 0) {
        return 0.0;
    }

    return (static_cast<double>(record.revenue) /
            record.target_revenue) * 100.0;
}

// Alert structure
struct Alert {
    string severity;
    string name;
    string action;
    int priority;
};

// Main T12 function
void printReport(const vector<DayRecord>& records,
                 const string& storeId,
                 const string& date) {

    const DayRecord* currentRecord = nullptr;
    const DayRecord* previousRecord = nullptr;

    // Find the requested store and date
    for (const DayRecord& record : records) {
        if (record.store_id == storeId &&
            record.date == date) {
            currentRecord = &record;
            break;
        }
    }

    if (currentRecord == nullptr) {
        cout << "Error: No data found for store "
             << storeId << " on " << date << ".\n";
        return;
    }

    // Find the most recent earlier available date
    for (const DayRecord& record : records) {
        if (record.store_id == storeId &&
            record.date < date) {

            if (previousRecord == nullptr ||
                record.date > previousRecord->date) {
                previousRecord = &record;
            }
        }
    }

    double conversion =
        calculateConversionRate(*currentRecord);

    double achievement =
        calculateTargetAchievement(*currentRecord);

    cout << fixed << setprecision(2);

    // Display daily KPI report
    cout << "\n========== DAILY KPI REPORT ==========\n";
    cout << "Store ID: " << currentRecord->store_id << "\n";
    cout << "Date: " << currentRecord->date << "\n";

    cout << "\n--- Daily Performance ---\n";
    cout << "Visitors: " << currentRecord->visitors << "\n";
    cout << "Orders: " << currentRecord->orders << "\n";
    cout << "Revenue: " << currentRecord->revenue << " VND\n";
    cout << "Target Revenue: "
         << currentRecord->target_revenue << " VND\n";

    if (conversion < 0) {
        cout << "Conversion Rate: N/A\n";
    } else {
        cout << "Conversion Rate: "
             << conversion << "%\n";
    }

    cout << "Target Achievement: "
         << achievement << "%\n";

    cout << "Stockout Products: "
         << currentRecord->stockouts << "\n";

    // Compare with previous available date
    cout << "\n--- Comparison with Previous Available Date ---\n";

    if (previousRecord == nullptr) {
        cout << "No previous available data for comparison.\n";
    } else {
        cout << "Previous Date: "
             << previousRecord->date << "\n";

        double previousConversion =
            calculateConversionRate(*previousRecord);

        double previousAchievement =
            calculateTargetAchievement(*previousRecord);

        if (conversion >= 0 && previousConversion >= 0) {
            cout << "Conversion Rate Change: "
                 << conversion - previousConversion
                 << " percentage points\n";
        } else {
            cout << "Conversion Rate Change: N/A\n";
        }

        cout << "Target Achievement Change: "
             << achievement - previousAchievement
             << " percentage points\n";
    }

    // Generate alerts
    vector<Alert> alerts;

    if (currentRecord->stockouts > 3) {
        alerts.push_back({
            "HIGH",
            "Inventory Issue",
            "Check and restock shelves",
            1
        });
    }

    if (conversion >= 0 && conversion < 20.0) {
        alerts.push_back({
            "HIGH",
            "Low Conversion",
            "Review customer engagement",
            1
        });
    }

    if (achievement < 80.0) {
        alerts.push_back({
            "MEDIUM",
            "Sales Below Target",
            "Add staff support",
            2
        });
    }

    // Stable bubble sort: HIGH alerts before MEDIUM alerts
    for (size_t i = 0; i < alerts.size(); i++) {
        for (size_t j = 0; j + 1 < alerts.size() - i; j++) {
            if (alerts[j].priority > alerts[j + 1].priority) {
                Alert temp = alerts[j];
                alerts[j] = alerts[j + 1];
                alerts[j + 1] = temp;
            }
        }
    }

    // Display alerts and proposed actions
    cout << "\n--- Alerts and Proposed Actions ---\n";

    if (alerts.empty()) {
        cout << "No alerts. All KPI conditions are acceptable.\n";
    } else {
        for (size_t i = 0; i < alerts.size(); i++) {
            cout << i + 1 << ". [" << alerts[i].severity
                 << "] " << alerts[i].name << "\n";

            cout << "   Proposed Action: "
                 << alerts[i].action << "\n";

            cout << "   Status: PENDING\n";
        }
    }

    cout << "\n=====================================\n";
}

// T13: Print KPI trend for all available days of a store
void printTrend(const vector<DayRecord>& records,
                const string& storeId) {

    vector<DayRecord> trendRecords;

    // Collect records belonging to the selected store
    for (const DayRecord& record : records) {
        if (record.store_id == storeId) {
            trendRecords.push_back(record);
        }
    }

    if (trendRecords.empty()) {
        cout << "\nError: No data found for store "
             << storeId << ".\n";
        return;
    }

    // Sort records by date using bubble sort
    for (size_t i = 0; i < trendRecords.size(); i++) {
        for (size_t j = 0;
             j + 1 < trendRecords.size() - i; j++) {

            if (trendRecords[j].date > trendRecords[j + 1].date) {
                DayRecord temp = trendRecords[j];
                trendRecords[j] = trendRecords[j + 1];
                trendRecords[j + 1] = temp;
            }
        }
    }

    cout << "\n========== KPI TREND REPORT ==========\n";
    cout << "Store ID: " << storeId << "\n\n";

    cout << left
         << setw(13) << "Date"
         << right
         << setw(12) << "Conversion"
         << setw(15) << "Achievement"
         << setw(12) << "Stockouts"
         << "  Alerts\n";

    cout << string(72, '-') << "\n";

    // Display KPI trend for each available day
    for (const DayRecord& record : trendRecords) {

        double conversion = calculateConversionRate(record);
        double achievement = calculateTargetAchievement(record);

        // Generate alert codes
        string alertCodes = "";

        if (record.stockouts > 3) {
            alertCodes += "INV";
        }

        if (conversion >= 0 && conversion < 20.0) {
            if (!alertCodes.empty()) {
                alertCodes += ", ";
            }
            alertCodes += "CONV";
        }

        if (achievement < 80.0) {
            if (!alertCodes.empty()) {
                alertCodes += ", ";
            }
            alertCodes += "SALES";
        }

        if (alertCodes.empty()) {
            alertCodes = "-";
        }

        cout << left << setw(13) << record.date;

        cout << right << setw(11);

        if (conversion < 0) {
            cout << "N/A";
        } else {
            cout << fixed << setprecision(2)
                 << conversion << "%";
        }

        cout << setw(14) << fixed << setprecision(2)
             << achievement << "%";

        cout << setw(12) << record.stockouts;

        cout << "  " << alertCodes << "\n";
    }

    cout << string(72, '-') << "\n";
    cout << "Total available days: "
         << trendRecords.size() << "\n";

    cout << "======================================\n";
}

// T14: Calculate summary statistics
StoreSummary calculateSummary(
    const vector<DayRecord>& records,
    const string& storeId) {

    StoreSummary summary;

    vector<DayRecord> storeRecords;

    // Collect records for the selected store
    for (const DayRecord& record : records) {
        if (record.store_id == storeId) {
            storeRecords.push_back(record);
        }
    }

    // Sort records by date
    for (size_t i = 0; i < storeRecords.size(); i++) {
        for (size_t j = 0;
             j + 1 < storeRecords.size() - i; j++) {

            if (storeRecords[j].date > storeRecords[j + 1].date) {
                DayRecord temp = storeRecords[j];
                storeRecords[j] = storeRecords[j + 1];
                storeRecords[j + 1] = temp;
            }
        }
    }

    summary.totalDays = static_cast<int>(storeRecords.size());

    int currentStreak = 0;
    string currentStartDate;

    // Analyze each available day
    for (const DayRecord& record : storeRecords) {

        double conversion = calculateConversionRate(record);
        double achievement = calculateTargetAchievement(record);

        // Check HIGH alerts
        bool hasHighAlert = false;

        if (record.stockouts > 3) {
            hasHighAlert = true;
        }

        if (conversion >= 0 && conversion < 20.0) {
            hasHighAlert = true;
        }

        if (hasHighAlert) {
            summary.highAlertDays++;
        }

        // Find lowest valid conversion rate
        if (conversion >= 0) {
            if (!summary.hasValidConversion ||
                conversion < summary.lowestConversion) {

                summary.hasValidConversion = true;
                summary.lowestConversion = conversion;
                summary.lowestConversionDate = record.date;
            }
        }

        // Check whether this day has at least one alert
        bool hasAlert = false;

        if (record.stockouts > 3 ||
            (conversion >= 0 && conversion < 20.0) ||
            achievement < 80.0) {

            hasAlert = true;
        }

        // Calculate longest alert streak
        if (hasAlert) {
            if (currentStreak == 0) {
                currentStartDate = record.date;
            }

            currentStreak++;

            if (currentStreak > summary.longestAlertStreak) {
                summary.longestAlertStreak = currentStreak;
                summary.streakStartDate = currentStartDate;
                summary.streakEndDate = record.date;
            }
        } else {
            currentStreak = 0;
            currentStartDate = "";
        }
    }

    return summary;
}

// T14: Print summary report
void printSummary(const StoreSummary& summary,
                  const string& storeId) {

    cout << "\n========== STORE SUMMARY REPORT ==========\n";

    cout << "Store ID: " << storeId << "\n";

    cout << "\n--- HIGH Alert Statistics ---\n";

    cout << "HIGH-alert days: "
         << summary.highAlertDays << " / "
         << summary.totalDays << "\n";

    cout << "\n--- Lowest Conversion Rate ---\n";

    if (summary.hasValidConversion) {
        cout << "Lowest Conversion Rate: "
             << fixed << setprecision(2)
             << summary.lowestConversion << "%\n";

        cout << "Date: "
             << summary.lowestConversionDate << "\n";
    } else {
        cout << "No valid conversion rate available.\n";
    }

    cout << "\n--- Longest Alert Streak ---\n";

    if (summary.longestAlertStreak > 0) {
        cout << "Longest Alert Streak: "
             << summary.longestAlertStreak << " days\n";

        cout << "Start Date: "
             << summary.streakStartDate << "\n";

        cout << "End Date: "
             << summary.streakEndDate << "\n";
    } else {
        cout << "No alert streak found.\n";
    }

    cout << "==========================================\n";
}
