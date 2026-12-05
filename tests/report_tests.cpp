#define UNIT_TEST
#include "../src/main.cpp"

#include <cmath>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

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

bool contains(const string& text, const string& part) {
    return text.find(part) != string::npos;
}

// Sample days out of order, plus a zero-visitor day (2026-08-23).
vector<DayRecord> createTestRecords() {
    return {
        {"2026-08-22", "S001", 160, 40, 108000000, 100000000, 1},
        {"2026-08-20", "S001", 150, 31, 82500000, 100000000, 3},
        {"2026-08-23", "S001", 0, 0, 0, 100000000, 4},
        {"2026-08-21", "S001", 180, 27, 71000000, 100000000, 5}
    };
}

// Section 6 of the brief: p6 data/sample S001 2026-08-21.
const string SECTION6_OUTPUT =
    "DAILY STORE REPORT - S001 2026-08-21\n"
    "--------------------------------\n"
    "Visitors: 180   Orders: 27\n"
    "Conversion Rate    : 15.00%   (previous 20.67%, down 5.67 pts)\n"
    "Revenue            : 71.0M VND\n"
    "Target Achievement : 71.00%   (previous 82.50%, down 11.50 pts)\n"
    "Stock-out Products : 5        (previous 3)\n"
    "Compared with      : 2026-08-20\n"
    "\n"
    "ALERTS\n"
    "[HIGH]   Inventory Issue      5 products out of stock\n"
    "[HIGH]   Low Conversion       15.00% < threshold 20%\n"
    "[MEDIUM] Sales Below Target   71.00% < threshold 80%\n"
    "\n"
    "RECOMMENDED ACTIONS              Approval\n"
    "1. Check and restock shelves     PENDING\n"
    "2. Review customer engagement    PENDING\n"
    "3. Add staff support             PENDING\n"
    "Waiting for manager approval: 3\n"
    "\n"
    "TREND - S001 (3 days)\n"
    "Date        Conv     Target   Stockout  Alerts\n"
    "2026-08-20  20.67%   82.50%         3  -\n"
    "2026-08-21  15.00%   71.00%         5  HHM\n"
    "2026-08-22  25.00%  108.00%         1  -\n"
    "\n"
    "SUMMARY\n"
    "Days with HIGH alerts        : 1/3\n"
    "Lowest conversion            : 2026-08-21 (15.00%)\n"
    "Longest alert streak         : 1 days (2026-08-21 -> 2026-08-21)\n";

int main() {
    cout << "===== T12-T14 REPORT TESTS =====\n";

    // Whole report on the lecturer's sample file.
    vector<DayRecord> sample;
    bool loaded = loadDailyStore("data/sample/daily_store.csv", sample);
    ostringstream sampleOut;
    if (loaded) {
        printReport(sampleOut, sample, "S001", "2026-08-21");
        printTrend(sampleOut, sample, "S001");
        printSummary(sampleOut, calculateSummary(sample, "S001"));
    }
    check(loaded && sampleOut.str() == SECTION6_OUTPUT,
          "T12-T14: Sample output matches section 6 exactly");
    if (sampleOut.str() != SECTION6_OUTPUT) {
        cout << "----- actual -----\n" << sampleOut.str() << "------------------\n";
    }

    vector<DayRecord> records = createTestRecords();

    // T12: Daily report
    ostringstream daily;
    bool found = printReport(daily, records, "S001", "2026-08-21");
    string dailyText = daily.str();

    check(found && contains(dailyText, "DAILY STORE REPORT - S001 2026-08-21"),
          "T12: Display the requested store and date");
    check(contains(dailyText, "(previous 20.67%, down 5.67 pts)") &&
          contains(dailyText, "(previous 82.50%, down 11.50 pts)") &&
          contains(dailyText, "(previous 3)") &&
          contains(dailyText, "Compared with      : 2026-08-20"),
          "T12: Compare with the previous available date");
    check(contains(dailyText, "Revenue            : 71.0M VND"),
          "T12: Display revenue in millions of VND");
    check(dailyText.find("ALERTS") < dailyText.find("RECOMMENDED ACTIONS"),
          "T12: Display alerts before recommended actions");
    check(contains(dailyText, "Waiting for manager approval: 3"),
          "T12: Count actions waiting for approval");

    ostringstream missingDate;
    check(!printReport(missingDate, records, "S001", "2026-08-30") &&
          missingDate.str().empty(),
          "T12: Return false for a date with no data");

    ostringstream zeroVisitors;
    printReport(zeroVisitors, records, "S001", "2026-08-23");
    check(contains(zeroVisitors.str(), "Conversion Rate    : n/a      (previous 25.00%)") &&
          !contains(zeroVisitors.str(), "Low Conversion"),
          "T12: Print n/a and no Low Conversion when visitors are zero");

    ostringstream firstDay;
    printReport(firstDay, records, "S001", "2026-08-20");
    check(contains(firstDay.str(), "Compared with      : none (first day with data)") &&
          contains(firstDay.str(), "No alerts") &&
          contains(firstDay.str(), "Waiting for manager approval: 0"),
          "T12: Handle the first day and a day without alerts");

    // T13: Trend table
    ostringstream trend;
    printTrend(trend, records, "S001");
    string trendText = trend.str();
    size_t d20 = trendText.find("2026-08-20");
    size_t d21 = trendText.find("2026-08-21");
    size_t d22 = trendText.find("2026-08-22");
    size_t d23 = trendText.find("2026-08-23");
    check(d20 < d21 && d21 < d22 && d22 < d23 && d23 != string::npos,
          "T13: Display records in ascending date order");
    check(contains(trendText, "TREND - S001 (4 days)"),
          "T13: Display the number of days");
    check(contains(trendText, "2026-08-23  n/a       0.00%         4  HM"),
          "T13: Display n/a conversion and HM codes for a zero-visitor day");

    ostringstream missingStore;
    check(!printTrend(missingStore, records, "S999") &&
          missingStore.str().empty(),
          "T13: Return false for a store with no records");

    // T14: Summary
    StoreSummary summary = calculateSummary(records, "S001");
    check(summary.totalDays == 4 && summary.highAlertDays == 2,
          "T14: Count all days and HIGH-alert days");
    check(summary.hasValidConversion &&
          fabs(summary.lowestConversion - 15.0) < 0.001 &&
          summary.lowestConversionDate == "2026-08-21",
          "T14: Lowest conversion skips the n/a day");
    // 08-22 has no alert, so 08-21 and 08-23 are two 1-day runs; the first wins.
    check(summary.longestAlertStreak == 1 &&
          summary.streakStartDate == "2026-08-21" &&
          summary.streakEndDate == "2026-08-21",
          "T14: Longest alert streak keeps the first of equal runs");

    // T14: Tie keeps the earlier streak; a missing calendar day does not break it.
    vector<DayRecord> tie = {
        {"2026-08-01", "S002", 100, 10, 90, 100, 0},
        {"2026-08-03", "S002", 100, 10, 90, 100, 0},
        {"2026-08-04", "S002", 100, 30, 90, 100, 0},
        {"2026-08-05", "S002", 100, 10, 90, 100, 0},
        {"2026-08-06", "S002", 100, 10, 90, 100, 0}
    };
    StoreSummary tieSummary = calculateSummary(tie, "S002");
    check(tieSummary.longestAlertStreak == 2 &&
          tieSummary.streakStartDate == "2026-08-01" &&
          tieSummary.streakEndDate == "2026-08-03",
          "T14: Tie keeps the first streak across a missing date");

    StoreSummary emptySummary = calculateSummary(records, "S999");
    ostringstream emptyOut;
    printSummary(emptyOut, emptySummary);
    check(emptySummary.totalDays == 0 &&
          contains(emptyOut.str(), "Lowest conversion            : n/a") &&
          contains(emptyOut.str(), "Longest alert streak         : 0 days\n"),
          "T14: Handle a store with no records");

    cout << "\n===== TEST SUMMARY =====\n";
    cout << "Passed: " << passed << '\n';
    cout << "Failed: " << failed << '\n';

    return failed == 0 ? 0 : 1;
}
