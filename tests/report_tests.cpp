
#define main smartretail_program_main
#include "../src/main.cpp"
#undef main

#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <cmath>

using namespace std;

int passed = 0;
int failed = 0;

void check(bool condition, const string& testName) {
    if (condition) {
        cout << "[PASS] " << testName << '\n';
        passed++;
    } else {
        cout << "[FAIL] " << testName << '\n';
        failed++;
    }
}

vector<DayRecord> createTestRecords() {
    return {
        {"2026-08-22", "S001", 160, 40, 108000000, 100000000, 1},
        {"2026-08-20", "S001", 150, 31, 82500000, 100000000, 3},
        {"2026-08-23", "S001", 0, 0, 0, 100000000, 4},
        {"2026-08-21", "S001", 180, 27, 71000000, 100000000, 5}
    };
}

template <typename Function>
string captureReportOutput(Function function) {
    ostringstream output;
    streambuf* oldBuffer = cout.rdbuf(output.rdbuf());

    function();

    cout.rdbuf(oldBuffer);
    return output.str();
}

int main() {
    vector<DayRecord> records = createTestRecords();

    cout << "===== T12-T14 REPORT TESTS =====\n";

    // T12: Daily KPI report
    string dailyOutput = captureReportOutput([&]() {
        printReport(records, "S001", "2026-08-21");
    });

    check(
    dailyOutput.find("[HIGH] Inventory Issue") != string::npos,
    "T12: Detect HIGH Inventory Issue"
);

    check(
        dailyOutput.find("2026-08-21") != string::npos,
        "T12: Display the requested date"
    );

    string missingDateOutput = captureReportOutput([&]() {
        printReport(records, "S001", "2026-08-30");
    });

    check(
        missingDateOutput.find("No data found") != string::npos,
        "T12: Handle a date with no available data"
    );
    string zeroVisitorOutput = captureReportOutput([&]() {
    printReport(records, "S001", "2026-08-23");
});

check(
    zeroVisitorOutput.find("Conversion Rate: N/A") != string::npos,
    "T12: Display N/A when visitors are zero"
);

    // T13: Trend report
    string trendOutput = captureReportOutput([&]() {
        printTrend(records, "S001");
    });

    size_t date20 = trendOutput.find("2026-08-20");
    size_t date21 = trendOutput.find("2026-08-21");
    size_t date22 = trendOutput.find("2026-08-22");
    size_t date23 = trendOutput.find("2026-08-23");

    check(
        date20 != string::npos &&
        date21 != string::npos &&
        date22 != string::npos &&
        date23 != string::npos &&
        date20 < date21 &&
        date21 < date22 &&
        date22 < date23,
        "T13: Display records in ascending date order"
    );
// T13: Verify alert codes are displayed as HHM without separators
size_t trendDate21 = trendOutput.find("2026-08-21");
size_t trendDate22 = trendOutput.find("2026-08-22");

string date21Row;

if (trendDate21 != string::npos &&
    trendDate22 != string::npos &&
    trendDate22 > trendDate21) {
    date21Row = trendOutput.substr(
        trendDate21,
        trendDate22 - trendDate21
    );
}

check(
    date21Row.find("HHM") != string::npos,
    "T13: Display consecutive alert codes HHM"
);
    check(
        trendOutput.find("Total available days: 4") != string::npos,
        "T13: Display the correct number of available days"
    );
    string missingStoreTrend = captureReportOutput([&]() {
    printTrend(records, "S999");
});

check(
    missingStoreTrend.find("No data found") != string::npos,
    "T13: Handle a store with no records"
);

    // T14: Summary calculations
    StoreSummary summary = calculateSummary(records, "S001");

    check(
        summary.totalDays == 4,
        "T14: Count all available records"
    );

    check(
        summary.highAlertDays == 2,
        "T14: Count HIGH-alert days"
    );

    check(
        summary.hasValidConversion &&
        fabs(summary.lowestConversion - 15.0) < 0.001 &&
        summary.lowestConversionDate == "2026-08-21",
        "T14: Find the lowest valid conversion rate"
    );

    check(
        summary.longestAlertStreak == 1 &&
        summary.streakStartDate == "2026-08-21" &&
        summary.streakEndDate == "2026-08-21",
        "T14: Calculate the longest alert streak"
    );
    string summaryOutput = captureReportOutput([&]() {
    printSummary(summary, "S001");
});

check(
    summaryOutput.find("HIGH-alert days: 2 / 4") != string::npos &&
    summaryOutput.find("Lowest Conversion Rate: 15.00%") != string::npos &&
    summaryOutput.find("Longest Alert Streak: 1 days") != string::npos,
    "T14: Print all summary statistics correctly"
);

    // T14: Non-existent store
    StoreSummary emptySummary = calculateSummary(records, "S999");

    check(
        emptySummary.totalDays == 0 &&
        emptySummary.highAlertDays == 0 &&
        !emptySummary.hasValidConversion &&
        emptySummary.longestAlertStreak == 0,
        "T14: Handle a store with no records"
    );

    cout << "\n===== TEST SUMMARY =====\n";
    cout << "Passed: " << passed << '\n';
    cout << "Failed: " << failed << '\n';

    return failed == 0 ? 0 : 1;
}
