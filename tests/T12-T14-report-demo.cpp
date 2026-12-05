// Review-only executable. The production entry point belongs to T15.
#define UNIT_TEST
#include "../src/main.cpp"

int main(int argc, char* argv[]) {
    if (argc != 4) {
        cerr << "Usage: report_demo <data_folder> <store_id> <date>\n";
        return 1;
    }
    vector<DayRecord> records;
    if (!loadDailyStore(string(argv[1]) + "/daily_store.csv", records)) return 1;
    vector<DayRecord> days = filterStoreDays(records, argv[2]);
    sortDaysByDate(days);
    int selected = findDay(days, argv[3], 0, static_cast<int>(days.size()) - 1);
    if (selected == -1) {
        cerr << "Error: No data found for the selected store/date.\n";
        return 1;
    }
    printReport(records, argv[2], argv[3]);
    printTrend(records, argv[2]);
    printSummary(calculateSummary(records, argv[2]), argv[2]);
    return 0;
}
