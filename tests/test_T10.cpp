#define UNIT_TEST
#include "../src/main.cpp"

int main() {
    // TC1: Rule evaluation order & equal-severity stability (sev=3)
    DayRecord d1 = {"2026-08-20", "S001", 100, 10, 5000000, 10000000, 5};
    vector<Alert> r1 = evaluateDay(d1);
    cout << "TC1 (all 3 rules, size=" << r1.size() << "):\n";
    for (size_t i = 0; i < r1.size(); ++i) {
        cout << "  [" << i << "] sev=" << r1[i].severity << " | " << r1[i].type << "\n";
    }

    // TC2: visitors = 0 -> skips Low Conversion safely
    DayRecord d2 = {"2026-08-21", "S001", 0, 0, 5000000, 10000000, 4};
    vector<Alert> r2 = evaluateDay(d2);
    cout << "TC2 (visitors=0, size=" << r2.size() << "):\n";
    for (size_t i = 0; i < r2.size(); ++i) {
        cout << "  [" << i << "] sev=" << r2[i].severity << " | " << r2[i].type << "\n";
    }

    // TC3: Empty & singleton vectors in sortAlerts
    vector<Alert> emptyAlerts;
    sortAlerts(emptyAlerts);
    vector<Alert> singleAlert = {{2, "Sales Below Target", "75.00% < threshold 80%", "Add staff support"}};
    sortAlerts(singleAlert);
    cout << "TC3 (empty=" << emptyAlerts.size() << ", singleton=" << singleAlert.size() << "): OK\n";

    // TC4: Equal-severity stability directly in sortAlerts
    vector<Alert> mixed = {
        {2, "Target_A", "d1", "a1"},
        {3, "Inv_B", "d2", "a2"},
        {3, "Conv_C", "d3", "a3"},
        {2, "Target_D", "d4", "a4"}
    };
    sortAlerts(mixed);
    cout << "TC4 (stability): ";
    for (size_t i = 0; i < mixed.size(); ++i) {
        cout << mixed[i].type << "(sev=" << mixed[i].severity << ") ";
    }
    cout << "\n";
    return 0;
}
