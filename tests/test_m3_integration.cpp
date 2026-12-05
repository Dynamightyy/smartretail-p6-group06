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
        cerr << "[FAIL] " << name << '\n';
    }
}

bool nearValue(double actual, double expected) {
    return fabs(actual - expected) < 0.0001;
}

int main() {
    vector<DayRecord> records;

    // M3-01: Load the official sample dataset.
    bool loaded = loadDailyStore(
        "data/sample/daily_store.csv", records
    );

    check(loaded, "M3-01: Sample CSV loads successfully");
    check(records.size() == 3, "M3-02: Sample contains 3 valid records");

    // Avoid indexing records if loading fails.
    if (!loaded || records.size() != 3) {
        cerr << "Cannot continue: unexpected sample data\n";
        return 1;
    }

    // M3-03: Check the actual sample dates and store IDs.
    check(
        records[0].date == "2026-08-20" &&
        records[1].date == "2026-08-21" &&
        records[2].date == "2026-08-22" &&
        records[0].store_id == "S001" &&
        records[1].store_id == "S001" &&
        records[2].store_id == "S001",
        "M3-03: Sample dates and store IDs"
    );

    // M3-04: Fixed KPI expectations from the sample CSV.
    const double expectedConversion[] = {
        100.0 * 31 / 150,
        15.0,
        25.0
    };

    const double expectedTarget[] = {
        82.5,
        71.0,
        108.0
    };

    bool kpiCorrect = true;

    for (size_t i = 0; i < records.size(); ++i) {
        KPIResult kpi = calculateKPI(records[i]);

        if (!kpi.conversionValid ||
            !nearValue(kpi.conversion, expectedConversion[i]) ||
            !nearValue(kpi.targetAchievement, expectedTarget[i])) {
            kpiCorrect = false;
        }
    }

    check(kpiCorrect, "M3-04: Sample KPI expected values");

    // M3-05: No alerts on the first and third sample days.
    vector<Alert> day1 = evaluateDay(records[0]);
    vector<Alert> day3 = evaluateDay(records[2]);

    check(
        day1.empty() && day3.empty(),
        "M3-05: No alerts on healthy sample days"
    );

    // M3-06: Exact alerts on the second sample day.
    vector<Alert> day2 = evaluateDay(records[1]);

    bool alertsCorrect =
        day2.size() == 3;

    if (alertsCorrect) {
        alertsCorrect =
            day2[0].severity == 3 &&
            day2[0].type == "Inventory Issue" &&
            day2[0].detail == "5 products out of stock" &&
            day2[1].severity == 3 &&
            day2[1].type == "Low Conversion" &&
            day2[1].detail == "15.00% < threshold 20%" &&
            day2[2].severity == 2 &&
            day2[2].type == "Sales Below Target" &&
            day2[2].detail == "71.00% < threshold 80%";
    }

    check(alertsCorrect, "M3-06: Exact sample alerts and order");

    // M3-07: Exact proposed actions.
    vector<ProposedAction> actions =
        createProposedActions(day2);

    bool actionsCorrect = actions.size() == 3;

    if (actionsCorrect) {
        const string expectedActions[] = {
            "Check and restock shelves",
            "Review customer engagement",
            "Add staff support"
        };

        for (size_t i = 0; i < actions.size(); ++i) {
            if (actions[i].severity != day2[i].severity ||
                actions[i].type != day2[i].type ||
                actions[i].detail != day2[i].detail ||
                actions[i].action != expectedActions[i] ||
                actions[i].status != "PENDING") {
                actionsCorrect = false;
            }
        }
    }

    check(actionsCorrect, "M3-07: Proposed actions and PENDING status");

    // M3-08: Zero visitors means conversion is undefined.
    DayRecord zeroVisitors = {
        "2026-08-23", "S001", 0, 0,
        100000000, 100000000, 0
    };

    KPIResult zeroKPI = calculateKPI(zeroVisitors);
    vector<Alert> zeroAlerts = evaluateDay(zeroVisitors);

    check(
        !zeroKPI.conversionValid &&
        nearValue(zeroKPI.targetAchievement, 100.0) &&
        zeroAlerts.empty(),
        "M3-08: Zero visitors handled correctly"
    );

    // M3-09: Exact thresholds must not trigger alerts.
    DayRecord boundary = {
        "2026-08-24", "S001", 100, 20,
        80000000, 100000000, 3
    };

    check(
        evaluateDay(boundary).empty(),
        "M3-09: Alert thresholds are exclusive"
    );

    // M3-10: Multiple alert types and stable order.
    DayRecord allAlerts = {
        "2026-08-25", "S001", 100, 10,
        50000000, 100000000, 5
    };

    vector<Alert> multiple = evaluateDay(allAlerts);

    check(
        multiple.size() == 3 &&
        multiple[0].type == "Inventory Issue" &&
        multiple[1].type == "Low Conversion" &&
        multiple[2].type == "Sales Below Target",
        "M3-10: Three alerts in expected order"
    );

    // M3-11: Empty alerts produce no actions.
    vector<Alert> emptyAlerts;

    check(
        createProposedActions(emptyAlerts).empty(),
        "M3-11: Empty alerts produce no actions"
    );

    // M3-12: Missing CSV must be rejected.
    vector<DayRecord> missingRecords;

    check(
        !loadDailyStore(
            "data/sample/__missing_m3_test__.csv",
            missingRecords
        ) && missingRecords.empty(),
        "M3-12: Missing CSV is rejected"
    );

    cout << "\nRESULT: " << passed << " passed, "
         << failed << " failed\n";

    return failed == 0 ? 0 : 1;
}
