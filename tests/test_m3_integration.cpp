#define UNIT_TEST
#include "../src/main.cpp"

#include <cmath>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

int passed = 0;
int failed = 0;

void check(bool condition, const string& name) {
    if (condition) {
        ++passed;
        cout << "[PASS] " << name << '\n';
    } else {
        ++failed;
        cout << "[FAIL] " << name << '\n';
    }
}

bool nearValue(double actual, double expected) {
    return fabs(actual - expected) < 0.001;
}

// Sorted days of one store, as the report uses them.
vector<DayRecord> storeDays(const vector<DayRecord>& records,
                            const string& storeId) {
    vector<DayRecord> days = filterStoreDays(records, storeId);
    sortDaysByDate(days);
    return days;
}

int findIndex(const vector<DayRecord>& days, const string& date) {
    return findDay(days, date, 0, static_cast<int>(days.size()) - 1);
}

int main() {
    // ---------- Sample data set ----------
    vector<DayRecord> sample;
    bool loaded = loadDailyStore("data/sample/daily_store.csv", sample);

    check(loaded && sample.size() == 3,
          "M3-01: Sample CSV loads 3 valid records");
    if (!loaded || sample.size() != 3) {
        cout << "Cannot continue: unexpected sample data\n";
        return 1;
    }

    vector<DayRecord> s001 = storeDays(sample, "S001");

    if (s001.size() != 3) {
        check(false, "M3-02: S001 days sorted by date");
        cout << "Cannot continue: expected exactly 3 S001 records\n";
        return 1;
    }

    check(s001[0].date == "2026-08-20" &&
          s001[1].date == "2026-08-21" &&
          s001[2].date == "2026-08-22",
          "M3-02: S001 days sorted by date");

    // Expected values worked out by hand from the CSV.
    const double expectedConversion[] = {20.6667, 15.0, 25.0};
    const double expectedTarget[] = {82.5, 71.0, 108.0};
    bool kpiCorrect = true;
    for (size_t i = 0; i < s001.size(); ++i) {
        KPIResult kpi = calculateKPI(s001[i]);
        if (!kpi.conversionValid ||
            !nearValue(kpi.conversion, expectedConversion[i]) ||
            !nearValue(kpi.targetAchievement, expectedTarget[i])) {
            kpiCorrect = false;
        }
    }
    check(kpiCorrect, "M3-03: Sample KPIs 20.67/15.00/25.00% and 82.50/71.00/108.00%");

    // Selected day 2026-08-21 compared with 2026-08-20.
    int current = findIndex(s001, "2026-08-21");
    DayComparison cmp = compareDays(s001, current);
    check(current == 1 &&
          cmp.hasPrevious && cmp.previousDate == "2026-08-20" &&
          cmp.conversionChangeValid &&
          nearValue(cmp.conversionChangePts, -5.6667) &&
          nearValue(cmp.targetChangePts, -11.5) &&
          cmp.previousStockouts == 3,
          "M3-04: 2026-08-21 compared with 2026-08-20 (down 5.67 / 11.50 pts)");

    check(evaluateDay(s001[0]).empty() && evaluateDay(s001[2]).empty(),
          "M3-05: No alerts on 2026-08-20 and 2026-08-22");

    vector<Alert> alerts = evaluateDay(s001[1]);
    check(alerts.size() == 3 &&
          alerts[0].severity == 3 && alerts[0].type == "Inventory Issue" &&
          alerts[0].detail == "5 products out of stock" &&
          alerts[1].severity == 3 && alerts[1].type == "Low Conversion" &&
          alerts[1].detail == "15.00% < threshold 20%" &&
          alerts[2].severity == 2 && alerts[2].type == "Sales Below Target" &&
          alerts[2].detail == "71.00% < threshold 80%",
          "M3-06: Alerts HIGH, HIGH, MEDIUM in rule order (TC07)");

    vector<ProposedAction> actions = createProposedActions(alerts);
    check(actions.size() == 3 &&
          actions[0].action == "Check and restock shelves" &&
          actions[1].action == "Review customer engagement" &&
          actions[2].action == "Add staff support" &&
          actions[0].status == "PENDING" &&
          actions[1].status == "PENDING" &&
          actions[2].status == "PENDING",
          "M3-07: One PENDING action per alert");

    // ---------- Grading data set (data/full) ----------
    vector<DayRecord> full;
    bool fullLoaded = loadDailyStore("data/full/daily_store.csv", full);
    check(fullLoaded && full.size() == 89,
          "M3-08: Full CSV loads 89 valid records, skips 2 bad lines (TC04)");

    vector<DayRecord> s002 = storeDays(full, "S002");
    int exact = findIndex(s002, "2026-08-10");
    check(exact != -1 && evaluateDay(s002[exact]).empty(),
          "M3-09: S002 2026-08-10 on all three thresholds gives no alerts (TC02)");

    int afterGap = findIndex(s002, "2026-08-19");
    DayComparison gap = compareDays(s002, afterGap);
    check(findIndex(s002, "2026-08-18") == -1 &&
          gap.hasPrevious && gap.previousDate == "2026-08-17",
          "M3-10: S002 2026-08-19 compared with 2026-08-17 (TC03)");

    vector<DayRecord> s003 = storeDays(full, "S003");
    int closed = findIndex(s003, "2026-08-15");
    bool noLowConversion = true;
    if (closed != -1) {
        for (const Alert& alert : evaluateDay(s003[closed])) {
            if (alert.type == "Low Conversion") {
                noLowConversion = false;
            }
        }
    }
    check(closed != -1 && !calculateKPI(s003[closed]).conversionValid &&
          noLowConversion,
          "M3-11: S003 2026-08-15 has n/a conversion and no Low Conversion (TC06)");

    // ---------- Edge data sets ----------
    vector<DayRecord> empty;
    check(loadDailyStore("data/edge/empty/daily_store.csv", empty) &&
          empty.empty(),
          "M3-12: Empty data set loads with 0 records (TC05)");

    vector<DayRecord> dirty;
    check(loadDailyStore("data/edge/dirty/daily_store.csv", dirty) &&
          dirty.size() == 1,
          "M3-13: Dirty data set keeps 1 valid record (TC04)");

    vector<DayRecord> missing;
    check(!loadDailyStore("data/sample/__missing_m3_test__.csv", missing) &&
          missing.empty(),
          "M3-14: Missing CSV is rejected");

    cout << "\nRESULT: " << passed << " passed, "
         << failed << " failed\n";

    return failed == 0 ? 0 : 1;
}
