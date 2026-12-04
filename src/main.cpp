#include <cctype>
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

// Remove spaces at the beginning and end
string trim(string s) {
    size_t start = s.find_first_not_of(" \t\r\n");

    if (start == string::npos)
        return "";

    size_t end = s.find_last_not_of(" \t\r\n");

    return s.substr(start, end - start + 1);
}

// Split CSV line, supporting quoted fields
vector<string> splitCSV(const string& line) {
    vector<string> fields;
    string field;
    bool inQuotes = false;

    for (size_t i = 0; i < line.size(); i++) {
        char c = line[i];

        if (c == '"') {
            if (inQuotes && i + 1 < line.size()
                && line[i + 1] == '"') {
                field += '"';
                i++;
            } else {
                inQuotes = !inQuotes;
            }
        }
        else if (c == ',' && !inQuotes) {
            fields.push_back(trim(field));
            field.clear();
        }
        else {
            field += c;
        }
    }

    if (inQuotes)
        return {};

    fields.push_back(trim(field));
    return fields;
}

// Check whether a string contains a valid integer
bool parseInteger(const string& s, long long& value) {
    if (s.empty())
        return false;

    try {
        size_t pos;
        value = stoll(s, &pos);

        return pos == s.size();
    }
    catch (...) {
        return false;
    }
}

// Validate YYYY-MM-DD, including leap years
bool isValidDate(const string& date) {
    if (date.size() != 10 ||
        date[4] != '-' || date[7] != '-')
        return false;

    for (int i = 0; i < 10; i++) {
        if (i != 4 && i != 7 &&
            !isdigit(static_cast<unsigned char>(date[i])))
            return false;
    }

    int year = stoi(date.substr(0, 4));
    int month = stoi(date.substr(5, 2));
    int day = stoi(date.substr(8, 2));

    if (year < 1 || month < 1 || month > 12)
        return false;

    int days[] = {
        31, 28, 31, 30, 31, 30,
        31, 31, 30, 31, 30, 31
    };

    bool leapYear =
        (year % 400 == 0) ||
        (year % 4 == 0 && year % 100 != 0);

    if (leapYear)
        days[1] = 29;

    return day >= 1 && day <= days[month - 1];
}

// Validate and convert one CSV row into a DayRecord
bool parseRecord(
    const vector<string>& fields,
    DayRecord& record
) {
    if (fields.size() != 7)
        return false;

    long long visitors, orders;
    long long revenue, targetRevenue, stockouts;

    if (!isValidDate(fields[0]))
        return false;

    if (fields[1].empty())
        return false;

    if (!parseInteger(fields[2], visitors) ||
        !parseInteger(fields[3], orders) ||
        !parseInteger(fields[4], revenue) ||
        !parseInteger(fields[5], targetRevenue) ||
        !parseInteger(fields[6], stockouts))
        return false;

    if (visitors < 0 || orders < 0 ||
        revenue < 0 || stockouts < 0)
        return false;

    if (targetRevenue <= 0)
        return false;

    if (visitors > 2147483647LL ||
        orders > 2147483647LL ||
        stockouts > 2147483647LL)
        return false;

    record.date = fields[0];
    record.store_id = fields[1];
    record.visitors = static_cast<int>(visitors);
    record.orders = static_cast<int>(orders);
    record.revenue = revenue;
    record.target_revenue = targetRevenue;
    record.stockouts = static_cast<int>(stockouts);

    return true;
}

// Read CSV and save valid records into a vector
bool loadDailyStore(
    const string& filePath,
    vector<DayRecord>& records
) {
    records.clear();

    ifstream file(filePath);

    if (!file.is_open()) {
        cerr << "Error: Cannot open file: "
             << filePath << '\n';
        return false;
    }

    string line;
    int lineNumber = 0;

    if (!getline(file, line)) {
        cerr << "Error: CSV file is empty.\n";
        return false;
    }

    lineNumber++;

    // Remove UTF-8 BOM if present
    if (line.size() >= 3 &&
        static_cast<unsigned char>(line[0]) == 0xEF &&
        static_cast<unsigned char>(line[1]) == 0xBB &&
        static_cast<unsigned char>(line[2]) == 0xBF) {
        line.erase(0, 3);
    }

    const vector<string> expectedHeader = {
        "date", "store_id", "visitors", "orders",
        "revenue", "target_revenue", "stockout_products"
    };

    if (splitCSV(line) != expectedHeader) {
        cerr << "Error: Invalid CSV header.\n";
        return false;
    }

    while (getline(file, line)) {
        lineNumber++;

        if (trim(line).empty()) {
            cerr << "Warning: Invalid row at line "
                 << lineNumber << ". Skipped.\n";
            continue;
        }

        vector<string> fields = splitCSV(line);
        DayRecord record;

        if (!parseRecord(fields, record)) {
            cerr << "Warning: Invalid row at line "
                 << lineNumber << ". Skipped.\n";
            continue;
        }

        records.push_back(record);
    }

    if (records.empty()) {
        cerr << "Error: No valid records found in CSV.\n";
        return false;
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



#ifndef UNIT_TEST
int main(int argc, char* argv[]) {
    vector<DayRecord> records;

    string datasetDir = "data/sample";
    if (argc >= 2) {
        datasetDir = argv[1];
    }

    string filePath = datasetDir + "/daily_store.csv";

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
