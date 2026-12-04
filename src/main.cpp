#include "data_loader.h"
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <algorithm>
#include <iomanip>

using namespace std;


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



#ifndef UNIT_TEST
int main(int argc, char* argv[]) {
    vector<DayRecord> records;

    string dataPath = (argc > 1) ? argv[1] : "data/sample";
    string filePath = dataPath + "/daily_store.csv";

    if (!loadDailyStore(filePath, records)) {
        return 1;
    }

    cout << "Total records: " << records.size() << "\n";
    cout << fixed << setprecision(2);

    for (const DayRecord& d : records) {
        KPIResult kpi = calculateKPI(d);

        cout << "\nDate: " << d.date
             << " | Store: " << d.store_id << "\n";

        cout << "Conversion: ";
        if (kpi.conversionValid) {
            cout << kpi.conversion << "%\n";
        } else {
            cout << "n/a\n";
        }

        cout << "Target achievement: "
             << kpi.targetAchievement << "%\n";
    }

    return 0;
}
#endif
