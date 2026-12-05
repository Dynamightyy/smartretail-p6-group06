#define UNIT_TEST
#include "../src/main.cpp"
#include <cassert>
#include <cmath>
#include <iostream>
#include <vector>

using namespace std;

bool nearlyEqual(double a, double b) {
    return fabs(a - b) < 0.01;
}

int main() {
    vector<DayRecord> records;

    bool loaded = loadDailyStore(
        "data/sample/daily_store.csv", records
    );

    assert(loaded);
    assert(records.size() == 3);
    cout << "[PASS] M3-01: Sample CSV loaded\n";

    for (const DayRecord& d : records) {
        KPIResult kpi = calculateKPI(d);

        assert(kpi.conversionValid == (d.visitors > 0));

        assert(nearlyEqual(
            kpi.targetAchievement,
            100.0 * d.revenue / d.target_revenue
        ));

        if (d.visitors > 0) {
            assert(nearlyEqual(
                kpi.conversion,
                100.0 * d.orders / d.visitors
            ));
        }
    }
    cout << "[PASS] M3-02: KPI calculations\n";

    for (const DayRecord& d : records) {
        vector<Alert> alerts = evaluateDay(d);
        vector<ProposedAction> actions =
            createProposedActions(alerts);

        assert(actions.size() == alerts.size());

        for (size_t i = 0; i < alerts.size(); ++i) {
            assert(actions[i].severity == alerts[i].severity);
            assert(actions[i].type == alerts[i].type);
            assert(actions[i].detail == alerts[i].detail);
            assert(actions[i].action == alerts[i].action);
            assert(actions[i].status == "PENDING");
        }

        for (size_t i = 1; i < alerts.size(); ++i) {
            assert(alerts[i - 1].severity >= alerts[i].severity);
        }
    }
    cout << "[PASS] M3-03: Alerts and actions\n";
    cout << "[PASS] M3-04: Alert severity order\n";

    vector<Alert> emptyAlerts;
    vector<ProposedAction> emptyActions =
        createProposedActions(emptyAlerts);

    assert(emptyActions.empty());
    cout << "[PASS] M3-05: Empty alerts\n";

    cout << "\nALL M3 INTEGRATION TESTS PASSED\n";
    return 0;
}
