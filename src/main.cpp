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


// T12-T14 - Reporting and summary - Thanh Thao
// Shared dependencies T06-T11 are defined earlier in src/main.cpp.
struct StoreSummary {
    int highAlertDays = 0;
    int totalDays = 0;
    bool hasValidConversion = false;
    double lowestConversion = 0.0;
    string lowestConversionDate;
    int longestAlertStreak = 0;
    string streakStartDate;
    string streakEndDate;
};

// T12-T14 helper: a rate as "15.00%", or "n/a" when it cannot be computed.
string formatRate(bool valid, double value) {
    if (!valid) {
        return "n/a";
    }
    ostringstream oss;
    oss << fixed << setprecision(2) << value << '%';
    return oss.str();
}

// T12 helper: "(previous 20.67%, down 5.67 pts)".
string formatChange(bool previousValid, double previous,
                    bool changeValid, double change) {
    string text = "(previous " + formatRate(previousValid, previous);
    if (changeValid) {
        ostringstream oss;
        oss << fixed << setprecision(2);
        if (change > -0.005 && change < 0.005) {
            oss << ", no change";
        } else if (change > 0) {
            oss << ", up " << change << " pts";
        } else {
            oss << ", down " << -change << " pts";
        }
        text += oss.str();
    }
    return text + ")";
}

// T12: Print the selected day in the section 6 layout.
// Returns false (error on cerr) when the store/date has no data.
bool printReport(ostream& out, const vector<DayRecord>& records,
                 const string& storeId, const string& date) {
    vector<DayRecord> days = filterStoreDays(records, storeId);
    sortDaysByDate(days);
    int currentIndex = findDay(days, date, 0,
                               static_cast<int>(days.size()) - 1);
    if (currentIndex == -1) {
        cerr << "Error: No data found for store " << storeId
             << " on " << date << ".\n";
        return false;
    }

    const DayRecord& current = days[currentIndex];
    DayComparison cmp = compareDays(days, currentIndex);
    vector<Alert> alerts = evaluateDay(current);
    vector<ProposedAction> actions = createProposedActions(alerts);

    out << fixed << setprecision(2) << left;
    out << "DAILY STORE REPORT - " << storeId << ' ' << date << '\n';
    out << "--------------------------------\n";
    out << "Visitors: " << current.visitors
        << "   Orders: " << current.orders << '\n';

    out << "Conversion Rate    : " << setw(9)
        << formatRate(cmp.currentKPI.conversionValid,
                      cmp.currentKPI.conversion);
    if (cmp.hasPrevious) {
        out << formatChange(cmp.previousKPI.conversionValid,
                            cmp.previousKPI.conversion,
                            cmp.conversionChangeValid,
                            cmp.conversionChangePts);
    }
    out << '\n';

    out << "Revenue            : " << setprecision(1)
        << current.revenue / 1000000.0 << "M VND\n" << setprecision(2);

    out << "Target Achievement : " << setw(9)
        << formatRate(true, cmp.currentKPI.targetAchievement);
    if (cmp.hasPrevious) {
        out << formatChange(true, cmp.previousKPI.targetAchievement,
                            true, cmp.targetChangePts);
    }
    out << '\n';

    out << "Stock-out Products : " << setw(9) << current.stockouts;
    if (cmp.hasPrevious) {
        out << "(previous " << cmp.previousStockouts << ')';
    }
    out << '\n';

    out << "Compared with      : "
        << (cmp.hasPrevious ? cmp.previousDate : "none (first day with data)")
        << '\n';

    out << "\nALERTS\n";
    if (alerts.empty()) {
        out << "No alerts\n";
    }
    for (const Alert& alert : alerts) {
        out << setw(9) << (alert.severity == 3 ? "[HIGH]" : "[MEDIUM]")
            << setw(21) << alert.type << alert.detail << '\n';
    }

    out << "\nRECOMMENDED ACTIONS              Approval\n";
    if (actions.empty()) {
        out << "No recommended actions\n";
    }
    int pending = 0;
    for (size_t i = 0; i < actions.size(); ++i) {
        out << setw(33) << to_string(i + 1) + ". " + actions[i].action
            << actions[i].status << '\n';
        if (actions[i].status == "PENDING") {
            ++pending;
        }
    }
    out << "Waiting for manager approval: " << pending << '\n';
    out << right;
    return true;
}

// T13: Print every available day of the store, oldest first.
// Returns false (error on cerr) when the store has no data.
bool printTrend(ostream& out, const vector<DayRecord>& records,
                const string& storeId) {
    vector<DayRecord> days = filterStoreDays(records, storeId);
    sortDaysByDate(days);
    if (days.empty()) {
        cerr << "Error: No data found for store " << storeId << ".\n";
        return false;
    }

    out << "\nTREND - " << storeId << " (" << days.size() << " days)\n";
    out << "Date        Conv     Target   Stockout  Alerts\n";
    for (const DayRecord& day : days) {
        KPIResult kpi = calculateKPI(day);
        vector<Alert> alerts = evaluateDay(day);
        string codes;
        for (const Alert& alert : alerts) {
            codes += (alert.severity == 3 ? 'H' : 'M');
        }
        if (codes.empty()) {
            codes = "-";
        }
        out << left << setw(12) << day.date
            << setw(6) << formatRate(kpi.conversionValid, kpi.conversion)
            << right << setw(9) << formatRate(true, kpi.targetAchievement)
            << setw(10) << day.stockouts << "  " << codes << '\n';
    }
    return true;
}

// T14: Derive summary metrics; reuse the shared KPI and alert rules.
StoreSummary calculateSummary(const vector<DayRecord>& records,
                              const string& storeId) {
    StoreSummary summary;
    vector<DayRecord> days = filterStoreDays(records, storeId);
    sortDaysByDate(days);
    summary.totalDays = static_cast<int>(days.size());

    int currentStreak = 0;
    string currentStartDate;
    for (const DayRecord& day : days) {
        KPIResult kpi = calculateKPI(day);
        vector<Alert> alerts = evaluateDay(day);
        bool hasHighAlert = false;
        for (const Alert& alert : alerts) {
            if (alert.severity == 3) hasHighAlert = true;
        }
        if (hasHighAlert) ++summary.highAlertDays;

        if (kpi.conversionValid &&
            (!summary.hasValidConversion ||
             kpi.conversion < summary.lowestConversion)) {
            summary.hasValidConversion = true;
            summary.lowestConversion = kpi.conversion;
            summary.lowestConversionDate = day.date;
        }

        if (!alerts.empty()) {
            if (currentStreak == 0) currentStartDate = day.date;
            ++currentStreak;
            if (currentStreak > summary.longestAlertStreak) {
                summary.longestAlertStreak = currentStreak;
                summary.streakStartDate = currentStartDate;
                summary.streakEndDate = day.date;
            }
        } else {
            currentStreak = 0;
            currentStartDate.clear();
        }
    }
    return summary;
}

// T14: Print the result returned by calculateSummary().
void printSummary(ostream& out, const StoreSummary& summary) {
    out << "\nSUMMARY\n";
    out << "Days with HIGH alerts        : " << summary.highAlertDays
        << '/' << summary.totalDays << '\n';
    out << "Lowest conversion            : ";
    if (summary.hasValidConversion) {
        out << summary.lowestConversionDate << " ("
            << formatRate(true, summary.lowestConversion) << ")\n";
    } else {
        out << "n/a\n";
    }
    out << "Longest alert streak         : "
        << summary.longestAlertStreak << " days";
    if (summary.longestAlertStreak > 0) {
        out << " (" << summary.streakStartDate << " -> "
            << summary.streakEndDate << ')';
    }
    out << '\n';
}

#ifndef UNIT_TEST
// T15 - Main integration - Ly Ly
int main(int argc, char* argv[]) {
    if (argc < 2 || argc > 4) {
        cerr << "Usage: p6 <data_folder> [store_id] [date]\n";
        return 1;
    }

    string dataFolder = argv[1];
    string filePath = dataFolder + "/daily_store.csv";

    string storeId = "S001";
    string selectedDate = "";

    if (argc >= 3) {
        storeId = argv[2];
    }

    if (argc == 4) {
        selectedDate = argv[3];
    }

    vector<DayRecord> records;

    if (!loadDailyStore(filePath, records)) {
        return 1;
    }


    if (records.empty()) {
        cerr << "Error: No valid records found.\n";
        return 1;
    }

    vector<DayRecord> storeDays = filterStoreDays(records, storeId);

    if (storeDays.empty()) {
        cerr << "Error: No data found for store " << storeId << "\n";
        return 1;
    }

    sortDaysByDate(storeDays);


    if (argc < 4) {
        selectedDate = storeDays.back().date;
    }

    int currentIndex = findDay(
        storeDays,
        selectedDate,
        0,
        static_cast<int>(storeDays.size()) - 1
    );

    if (currentIndex == -1) {
        cerr << "Error: Date " << selectedDate
             << " not found for store " << storeId << "\n";
        return 1;
    }

    if (!printReport(cout, records, storeId, selectedDate)) {
        return 1;
    }

    if (!printTrend(cout, records, storeId)) {
        return 1;
    }

    StoreSummary summary = calculateSummary(records, storeId);
    printSummary(cout, summary);

    return 0;
}
#endif
