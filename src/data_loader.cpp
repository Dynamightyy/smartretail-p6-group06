
#include "data_loader.h"

#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <cctype>

using namespace std;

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
