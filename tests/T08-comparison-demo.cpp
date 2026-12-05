// A focused T08 demonstration, separate from the production entry point.
#define UNIT_TEST
#include "../src/main.cpp"

int main() {
    vector<DayRecord> records;
    if (!loadDailyStore("data/sample/daily_store.csv", records)) return 1;
    vector<DayRecord> days = filterStoreDays(records, "S001");
    sortDaysByDate(days);
    int selected = findDay(days, "2026-08-21", 0,
                           static_cast<int>(days.size()) - 1);
    DayComparison result = compareDays(days, selected);
    if (!result.currentFound) {
        cout << "Selected store/date has no data.\n";
        return 1;
    }
    cout << "Current date: " << result.currentDate << '\n';
    if (!result.hasPrevious) {
        cout << "No previous available date.\n";
        return 0;
    }
    cout << "Previous date: " << result.previousDate << '\n';
    cout << fixed << setprecision(2);
    cout << "Conversion change: ";
    if (result.conversionChangeValid) {
        cout << result.conversionChangePts << " pts\n";
    } else {
        cout << "n/a\n";
    }
    cout << "Target achievement change: " << result.targetChangePts << " pts\n";
    cout << "Stockouts: " << result.currentStockouts
         << " (previous " << result.previousStockouts << ")\n";
    return 0;
}
