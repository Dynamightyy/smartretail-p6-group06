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
    if (!printReport(cout, records, argv[2], argv[3])) return 1;
    printTrend(cout, records, argv[2]);
    printSummary(cout, calculateSummary(records, argv[2]));
    return 0;
}
