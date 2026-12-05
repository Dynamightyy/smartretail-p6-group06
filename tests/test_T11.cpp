#define UNIT_TEST
#include "../src/main.cpp"
#include <cassert>

int main() {
    // TC1: Empty alerts -> empty proposed actions
    vector<Alert> emptyAlerts;
    vector<ProposedAction> res1 = createProposedActions(emptyAlerts);
    assert(res1.empty());
    cout << "[PASS] TC1 (empty): size=" << res1.size() << "\n";

    // TC2: Single MEDIUM alert -> check size before indexing, verify PENDING status
    DayRecord dSingle = {"2026-08-20", "S001", 100, 30, 7500000, 10000000, 0};
    vector<ProposedAction> res2 = createProposedActions(evaluateDay(dSingle));
    assert(res2.size() == 1);
    assert(res2[0].severity == 2);
    assert(res2[0].type == "Sales Below Target");
    assert(!res2[0].detail.empty());
    assert(res2[0].action == "Add staff support");
    assert(res2[0].status == "PENDING");
    cout << "[PASS] TC2 (single): size=" << res2.size()
         << " | type=" << res2[0].type
         << " | action=" << res2[0].action
         << " | status=" << res2[0].status << "\n";

    // TC3: Multiple alerts (HIGH, HIGH, MEDIUM) -> check size, order & PENDING status
    DayRecord dMulti = {"2026-08-21", "S001", 100, 10, 5000000, 10000000, 5};
    vector<ProposedAction> res3 = createProposedActions(evaluateDay(dMulti));
    assert(res3.size() == 3);

    assert(res3[0].severity == 3);
    assert(res3[0].type == "Inventory Issue");
    assert(!res3[0].detail.empty());
    assert(res3[0].action == "Check and restock shelves");
    assert(res3[0].status == "PENDING");

    assert(res3[1].severity == 3);
    assert(res3[1].type == "Low Conversion");
    assert(!res3[1].detail.empty());
    assert(res3[1].action == "Review customer engagement");
    assert(res3[1].status == "PENDING");

    assert(res3[2].severity == 2);
    assert(res3[2].type == "Sales Below Target");
    assert(!res3[2].detail.empty());
    assert(res3[2].action == "Add staff support");
    assert(res3[2].status == "PENDING");

    cout << "[PASS] TC3 (multi): size=" << res3.size()
         << " | order=HIGH,HIGH,MEDIUM | all status=PENDING\n";
    cout << "RESULT: ALL T11 UNIT TESTS PASSED\n";

    return 0;
}
