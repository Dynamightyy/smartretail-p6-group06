#define UNIT_TEST
#include "../src/main.cpp"

int main() {
    // TC1: Empty alerts -> empty proposed actions
    vector<Alert> emptyAlerts;
    vector<ProposedAction> res1 = createProposedActions(emptyAlerts);
    cout << "TC1 (empty): size=" << res1.size() << "\n";

    // TC2: Single alert -> 1 PENDING action
    DayRecord dSingle = {"2026-08-20", "S001", 100, 30, 7500000, 10000000, 0};
    vector<ProposedAction> res2 = createProposedActions(evaluateDay(dSingle));
    cout << "TC2 (single): size=" << res2.size()
         << " | type=" << res2[0].type
         << " | action=" << res2[0].action
         << " | status=" << res2[0].status << "\n";

    // TC3: Multiple alerts (HIGH, HIGH, MEDIUM) -> preserves order & all PENDING
    DayRecord dMulti = {"2026-08-21", "S001", 100, 10, 5000000, 10000000, 5};
    vector<ProposedAction> res3 = createProposedActions(evaluateDay(dMulti));
    cout << "TC3 (multi, size=" << res3.size() << "):\n";
    for (size_t i = 0; i < res3.size(); ++i) {
        cout << "  [" << i << "] sev=" << res3[i].severity
             << " | " << res3[i].type
             << " -> " << res3[i].action
             << " [" << res3[i].status << "]\n";
    }

    return 0;
}
