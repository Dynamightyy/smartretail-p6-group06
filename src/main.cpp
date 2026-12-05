#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <algorithm>
#include <iomanip>

using namespace std;

struct DayRecord {
    string date;
    string store_id;
    int visitors;
    int orders;
    long long revenue;
    long long target_revenue;
    int stockouts;
};
struct Alert {
    int severity; // 3 = HIGH, 2 = MEDIUM
    string type;
    string detail;
    string action;
};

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
bool checkInventory(const DayRecord& d, Alert& alert) {
    if (d.stockouts <= 3) {
        return false;
    }
    alert.severity = 3;
    alert.type = "Inventory Issue";
    alert.detail = to_string(d.stockouts) + " products out of stock";
    alert.action = "Check and restock shelves";
    return true;
}


bool checkConversion(const DayRecord& d, Alert& alert) {
    if (d.visitors <= 0) {
        return false;
    }
    double conversion = (static_cast<double>(d.orders) / d.visitors) * 100.0;
    if (conversion >= 20.0) {
        return false;
    }
    ostringstream oss;
    oss << fixed << setprecision(2) << conversion << "% < threshold 20%";

    alert.severity = 3;
    alert.type = "Low Conversion";
    alert.detail = oss.str();
    alert.action = "Review customer engagement";
    return true;
}

bool checkTarget(const DayRecord& d, Alert& alert) {
    if (d.target_revenue <= 0) {
        return false;
    }
    double achievement = (static_cast<double>(d.revenue) / d.target_revenue) * 100.0;
    if (achievement >= 80.0) {
        return false;
    }
    ostringstream oss;
    oss << fixed << setprecision(2) << achievement << "% < threshold 80%";

    alert.severity = 2;
    alert.type = "Sales Below Target";
    alert.detail = oss.str();
    alert.action = "Add staff support";
    return true;
}
void sortAlerts(vector<Alert>& alerts) {
    int n = static_cast<int>(alerts.size());
    for (int pass = 0; pass < n - 1; ++pass) {
        bool swapped = false;
        for (int i = 0; i < n - 1 - pass; ++i) {
            if (alerts[i].severity < alerts[i + 1].severity) {
                Alert temp = alerts[i];
                alerts[i] = alerts[i + 1];
                alerts[i + 1] = temp;
                swapped = true;
            }
        }
        if (!swapped) {
            break;
        }
    }
}

vector<Alert> evaluateDay(const DayRecord& d) {
    vector<Alert> alerts;
    Alert temp;

    if (checkInventory(d, temp)) {
        alerts.push_back(temp);
    }
    if (checkConversion(d, temp)) {
        alerts.push_back(temp);
    }
    if (checkTarget(d, temp)) {
        alerts.push_back(temp);
    }

    sortAlerts(alerts);
    return alerts;
}
// T11 - Proposed actions generation
struct ProposedAction {
    int severity; 
    string type;
    string detail;
    string action;
    string status; 
};
vector<ProposedAction> createProposedActions(const vector<Alert>& alerts) {
    vector<ProposedAction> actions;
    for (const Alert& alert : alerts) {
        ProposedAction item;
        item.severity = alert.severity;
        item.type = alert.type;
        item.detail = alert.detail;
        item.action = alert.action;
        item.status = "PENDING";
        actions.push_back(item);
    }
    return actions;
}
bool isValidDate(const string& date) {
    if (date.size() != 10 ||
        date[4] != '-' || date[7] != '-') {
        return false;
    }

    for (int i = 0; i < 10; i++) {
        if (i == 4 || i == 7) continue;

        if (date[i] < '0' || date[i] > '9') {
            return false;
        }
    }

    int year = stoi(date.substr(0, 4));
    int month = stoi(date.substr(5, 2));
    int day = stoi(date.substr(8, 2));

    if (year < 1 || month < 1 || month > 12) {
        return false;
    }

    int daysInMonth[] = {
        31, 28, 31, 30, 31, 30,
        31, 31, 30, 31, 30, 31
    };

    bool leapYear = (year % 400 == 0) ||
                    (year % 4 == 0 && year % 100 != 0);

    if (leapYear) {
        daysInMonth[1] = 29;
    }

    return day >= 1 && day <= daysInMonth[month - 1];
}

bool loadDailyStore(const string& path, vector<DayRecord>& records) {
    ifstream file(path);

    (void)records;

    if (!file.is_open()) {
        cerr << "Error: Cannot open file " << path << "\n";
        return false;
    }

    string line;
    if (!getline(file, line)) {
    cerr << "Error: Empty CSV file\n";
    return false;
};
    string expectedHeader =
    "date,store_id,visitors,orders,revenue,target_revenue,stockout_products";

    if (line != expectedHeader) {
        cerr << "Error: Invalid CSV header\n";
        return false;
    }

    int lineNumber = 1;

    while (getline(file, line)) {
    lineNumber++;

    int commaCount = count(line.begin(), line.end(), ',');

    if (commaCount != 6) {
        cerr << "Warning: Invalid column count at line "
         << lineNumber << "\n";
        continue;
    }

    stringstream ss(line);
    string date, store_id;

    getline(ss, date, ',');
    getline(ss, store_id, ',');
    
    if (date.empty() || store_id.empty()) {
        cerr << "Warning: Empty date or store_id at line "
         << lineNumber << "\n";
        continue;
    }

    if (!isValidDate(date)) {
        cerr << "Warning: Invalid date at line "
            << lineNumber << "\n";
        continue;
    }
    
    string visitors, orders, revenue, target_revenue, stockouts;

        getline(ss, visitors, ',');
        getline(ss, orders, ',');
        getline(ss, revenue, ',');
        getline(ss, target_revenue, ',');
        getline(ss, stockouts, ',');

        int visitorsNumber;
        stringstream visitorStream(visitors);
        char extra;

        if (!(visitorStream >> visitorsNumber)
            || visitorsNumber < 0
            || (visitorStream >> extra)) {

            cerr << "Warning: Invalid visitors at line "
                << lineNumber << "\n";
            continue;
        }

        int ordersNumber;
        stringstream orderStream(orders);
        char extraOrder;

        if (!(orderStream >> ordersNumber)
            || ordersNumber < 0
            || (orderStream >> extraOrder)) {

            cerr << "Warning: Invalid orders at line "
                << lineNumber << "\n";
            continue;
        }

        long long revenueNumber;
        stringstream revenueStream(revenue);
        char extraRevenue;

        if (!(revenueStream >> revenueNumber)
            || revenueNumber < 0
            || (revenueStream >> extraRevenue)) {

            cerr << "Warning: Invalid revenue at line "
                 << lineNumber << "\n";
            continue;
        }

        long long targetRevenueNumber;
        stringstream targetStream(target_revenue);
        char extraTarget;

        if (!(targetStream >> targetRevenueNumber)
            || targetRevenueNumber <= 0
            || (targetStream >> extraTarget)) {

            cerr << "Warning: Invalid target_revenue at line "
                 << lineNumber << "\n";
            continue;
        }

        int stockoutsNumber;
        stringstream stockoutStream(stockouts);
        char extraStockout;

        if (!(stockoutStream >> stockoutsNumber)
            || stockoutsNumber < 0
            || (stockoutStream >> extraStockout)) {

            cerr << "Warning: Invalid stockouts at line "
                << lineNumber << "\n";
            continue;
        }

        DayRecord record;

        record.date = date;
        record.store_id = store_id;
        record.visitors = visitorsNumber;
        record.orders = ordersNumber;
        record.revenue = revenueNumber;
        record.target_revenue = targetRevenueNumber;
        record.stockouts = stockoutsNumber;

        records.push_back(record);
}

    return true;
}

// T06 - KPI calculation - Thu Hoai
struct KPIResult {
    double conversion = 0.0;
    double targetAchievement = 0.0;
    bool conversionValid = false;
};

// Input: a validated DayRecord with target_revenue > 0.
KPIResult calculateKPI(const DayRecord& d) {
    KPIResult result;

    if (d.visitors > 0) {
        result.conversion = 100.0 * d.orders / d.visitors;
        result.conversionValid = true;
    }

    result.targetAchievement =
        100.0 * d.revenue / d.target_revenue;

    return result;
}
// T07 - Store filtering and date processing - Thu Hoai
// Input records have already passed CSV validation.
vector<DayRecord> filterStoreDays(const vector<DayRecord>& records,
                                 const string& storeId) {
    vector<DayRecord> result;
    for (const DayRecord& record : records) {
        if (record.store_id == storeId) {
            result.push_back(record);
        }
    }
    return result;
}

void sortDaysByDate(vector<DayRecord>& days) {
    int n = static_cast<int>(days.size());
    for (int pass = 0; pass < n - 1; ++pass) {
        bool swapped = false;
        for (int i = 0; i < n - 1 - pass; ++i) {
            if (days[i].date > days[i + 1].date) {
                DayRecord temp = days[i];
                days[i] = days[i + 1];
                days[i + 1] = temp;
                swapped = true;
            }
        }
        if (!swapped) {
            break;
        }
    }
}

// Precondition: days contains one store and is sorted by ascending date.
// Initial bounds: left = 0, right = static_cast<int>(days.size()) - 1.
int findDay(const vector<DayRecord>& days, const string& date,
            int left, int right) {
    if (left > right) {
        return -1;
    }

    int mid = left + (right - left) / 2;
    if (days[mid].date == date) {
        return mid;
    }
    if (date < days[mid].date) {
        return findDay(days, date, left, mid - 1);
    }
    return findDay(days, date, mid + 1, right);
}

// Precondition: days contains one store and is sorted by ascending date.
// currentIndex is the selected date's index, or -1 when not found.
int previousDay(const vector<DayRecord>& days, int currentIndex) {
    if (currentIndex <= 0 ||
        currentIndex >= static_cast<int>(days.size())) {
        return -1;
    }
    return currentIndex - 1;
}


// T08 - Compare with the previous available store day - Thu Hoai
// Preconditions: validated records for one store, sorted by ascending date.
struct DayComparison {
    bool currentFound = false;
    bool hasPrevious = false;
    bool conversionChangeValid = false;

    string currentDate;
    string previousDate;
    KPIResult currentKPI;
    KPIResult previousKPI;
    int currentStockouts = 0;
    int previousStockouts = 0;

    double conversionChangePts = 0.0;
    double targetChangePts = 0.0;
};

DayComparison compareDays(const vector<DayRecord>& storeDays,
                          int currentIndex) {
    DayComparison result;

    if (currentIndex < 0 ||
        currentIndex >= static_cast<int>(storeDays.size())) {
        return result;
    }

    const DayRecord& current = storeDays[currentIndex];
    result.currentFound = true;
    result.currentDate = current.date;
    result.currentStockouts = current.stockouts;
    result.currentKPI = calculateKPI(current);

    int previousIndex = previousDay(storeDays, currentIndex);
    if (previousIndex == -1) {
        return result;
    }

    const DayRecord& previous = storeDays[previousIndex];
    result.hasPrevious = true;
    result.previousDate = previous.date;
    result.previousStockouts = previous.stockouts;
    result.previousKPI = calculateKPI(previous);

    result.targetChangePts =
        result.currentKPI.targetAchievement -
        result.previousKPI.targetAchievement;

    if (result.currentKPI.conversionValid &&
        result.previousKPI.conversionValid) {
        result.conversionChangeValid = true;
        result.conversionChangePts =
            result.currentKPI.conversion - result.previousKPI.conversion;
    }

    return result;
}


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
struct ReportAlert {
    string severity;
    string name;
    string detail;
    string action;
    int priority;
};

// Main T12 function
void printReport(const vector<DayRecord>& records,
                 const string& storeId,
                 const string& date) {

    int currentIndex = -1;
int previousIndex = -1;

// Find the requested store and date
for (size_t i = 0; i < records.size(); i++) {
    if (records[i].store_id == storeId &&
        records[i].date == date) {
        currentIndex = static_cast<int>(i);
        break;
    }
}

if (currentIndex == -1) {
    cout << "Error: No data found for store "
         << storeId << " on " << date << ".\n";
    return;
}

// Find the most recent earlier available date
for (size_t i = 0; i < records.size(); i++) {
    if (records[i].store_id == storeId &&
        records[i].date < date) {

        if (previousIndex == -1 ||
            records[i].date > records[previousIndex].date) {
            previousIndex = static_cast<int>(i);
        }
    }
}

const DayRecord& currentRecord = records[currentIndex];

    double conversion =
        calculateConversionRate(currentRecord);

    double achievement =
        calculateTargetAchievement(currentRecord);

    cout << fixed << setprecision(2);

    // Display daily KPI report
    cout << "\n========== DAILY KPI REPORT ==========\n";
    cout << "Store ID: " << currentRecord.store_id << "\n";
    cout << "Date: " << currentRecord.date << "\n";

    cout << "\n--- Daily Performance ---\n";
    cout << "Visitors: " << currentRecord.visitors << "\n";
    cout << "Orders: " << currentRecord.orders << "\n";
    cout << "Revenue: " << currentRecord.revenue << " VND\n";
    cout << "Target Revenue: "
         << currentRecord.target_revenue << " VND\n";

    if (conversion < 0) {
        cout << "Conversion Rate: N/A\n";
    } else {
        cout << "Conversion Rate: "
             << conversion << "%\n";
    }

    cout << "Target Achievement: "
         << achievement << "%\n";

    cout << "Stockout Products: "
         << currentRecord.stockouts << "\n";

    // Compare with previous available date
    cout << "\n--- Comparison with Previous Available Date ---\n";

    if (previousIndex == -1) {
    cout << "No previous available data for comparison.\n";
} else {
    const DayRecord& previousRecord = records[previousIndex];

    cout << "Previous Date: "
         << previousRecord.date << "\n";

    double previousConversion =
        calculateConversionRate(previousRecord);

    double previousAchievement =
        calculateTargetAchievement(previousRecord);
        cout << "Previous Conversion Rate: ";
if (previousConversion < 0) {
    cout << "N/A\n";
} else {
    cout << previousConversion << "%\n";
}

cout << "Previous Target Achievement: "
     << previousAchievement << "%\n";

cout << "Previous Stockout Products: "
     << previousRecord.stockouts << "\n";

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
    vector<ReportAlert> alerts;

    if (currentRecord.stockouts > 3) {
        alerts.push_back({
    "HIGH",
    "Inventory Issue",
    "Stockout products: " + to_string(currentRecord.stockouts) +
        " (threshold: > 3)",
    "Check and restock shelves",
    1
});
    }
ostringstream conversionStream;
conversionStream << fixed << setprecision(2) << conversion;
    if (conversion >= 0 && conversion < 20.0) {
        alerts.push_back({
    "HIGH",
    "Low Conversion",
    "Conversion rate: " + conversionStream.str() +
        "% (threshold: < 20%)",
    "Review customer engagement",
    1
});
    }
ostringstream achievementStream;
achievementStream << fixed << setprecision(2) << achievement;
    if (currentRecord.target_revenue > 0 &&
    achievement < 80.0) {
        alerts.push_back({
    "MEDIUM",
    "Sales Below Target",
    "Target achievement: " + achievementStream.str() +
        "% (threshold: < 80%)",
    "Add staff support",
    2
});
    }

    // Stable bubble sort: HIGH alerts before MEDIUM alerts
    for (size_t i = 0; i < alerts.size(); i++) {
        for (size_t j = 0; j + 1 < alerts.size() - i; j++) {
            if (alerts[j].priority > alerts[j + 1].priority) {
                ReportAlert temp = alerts[j];
                alerts[j] = alerts[j + 1];
                alerts[j + 1] = temp;
            }
        }
    }

    // Display alerts first
cout << "\n--- Alerts ---\n";

if (alerts.empty()) {
    cout << "No alerts. All KPI conditions are acceptable.\n";
} else {
    for (size_t i = 0; i < alerts.size(); i++) {
        cout << i + 1 << ". [" << alerts[i].severity
             << "] " << alerts[i].name << "\n";

        cout << "   Details: " << alerts[i].detail << "\n";
    }
}

// Display recommended actions after alerts
cout << "\n--- Recommended Actions ---\n";

if (alerts.empty()) {
    cout << "No recommended actions.\n";
} else {
    for (size_t i = 0; i < alerts.size(); i++) {
        cout << i + 1 << ". " << alerts[i].action << "\n";
        cout << "   Status: PENDING\n";
    }
}

cout << "Pending Actions: " << alerts.size() << "\n";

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

        // Generate alert codes: H = HIGH, M = MEDIUM
string alertCodes = "";

if (record.stockouts > 3) {
    alertCodes += "H";
}

if (conversion >= 0 && conversion < 20.0) {
    alertCodes += "H";
}

if (record.target_revenue > 0 && achievement < 80.0) {
    alertCodes += "M";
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
    (record.target_revenue > 0 && achievement < 80.0)) {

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


#ifndef UNIT_TEST
int main(int argc, char* argv[]) {
    vector<DayRecord> records;

    // Read dataset directory from command-line arguments
    string dataFolder = (argc > 1)
        ? argv[1]
        : "data/sample";

    string filePath = dataFolder + "/daily_store.csv";

    if (!loadDailyStore(filePath, records)) {
        return 1;
    }

    cout << "Total records: " << records.size() << "\n";

    // Select store
    string storeId = (argc > 2)
        ? argv[2]
        : "S001";

    // Find the latest available date if no date is supplied
    string date;

    if (argc > 3) {
        date = argv[3];
    } else {
        for (const DayRecord& record : records) {
            if (record.store_id == storeId &&
                record.date > date) {
                date = record.date;
            }
        }
    }

    if (date.empty()) {
        cerr << "Error: No data found for store "
             << storeId << ".\n";
        return 1;
    }

    // T12: Daily KPI report
    printReport(records, storeId, date);

    // T13: Trend report
    printTrend(records, storeId);

    // T14: Summary report
    StoreSummary summary = calculateSummary(records, storeId);
    printSummary(summary, storeId);

    return 0;
}
#endif
