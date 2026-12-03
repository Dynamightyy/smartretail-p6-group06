#define UNIT_TEST
#include "../src/main.cpp"

int main() {
    Alert a;

    // TC1 & TC2: checkInventory boundary (stockouts == 3 vs stockouts == 4)
    DayRecord d1 = {"2026-08-20", "S001", 100, 30, 10000000, 10000000, 3};
    DayRecord d2 = {"2026-08-21", "S001", 100, 30, 10000000, 10000000, 4};
    cout << "TC1 stockouts=3: " << checkInventory(d1, a) << "\n";
    cout << "TC2 stockouts=4: " << checkInventory(d2, a)
         << " | sev=" << a.severity << " | " << a.type << "\n";

    // TC3, TC4 & TC5: checkConversion boundary (visitors == 0, 20.00%, 19.90%)
    DayRecord d3 = {"2026-08-22", "S001", 0, 0, 0, 10000000, 0};
    DayRecord d4 = {"2026-08-23", "S001", 100, 20, 10000000, 10000000, 0};
    DayRecord d5 = {"2026-08-24", "S001", 1000, 199, 10000000, 10000000, 0};
    cout << "TC3 visitors=0:  " << checkConversion(d3, a) << "\n";
    cout << "TC4 conv=20.00%: " << checkConversion(d4, a) << "\n";
    cout << "TC5 conv=19.90%: " << checkConversion(d5, a)
         << " | sev=" << a.severity << " | " << a.detail << "\n";

    // TC6 & TC7: checkTarget boundary (80.00% vs 79.90%)
    DayRecord d6 = {"2026-08-25", "S001", 100, 30, 8000000, 10000000, 0};
    DayRecord d7 = {"2026-08-26", "S001", 100, 30, 7990000, 10000000, 0};
    cout << "TC6 achv=80.00%: " << checkTarget(d6, a) << "\n";
    cout << "TC7 achv=79.90%: " << checkTarget(d7, a)
         << " | sev=" << a.severity << " | " << a.detail << "\n";

    return 0;
}
