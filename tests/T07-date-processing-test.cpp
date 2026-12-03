// Additional T07 tests. Production code remains in src/main.cpp.
#define main smartRetailProgramMain
#include "../src/main.cpp"
#undef main

int main() {
    int passed = 0;
    int failed = 0;
    const auto check = [&](bool ok, const string& name) {
        cout << (ok ? "PASS " : "FAIL ") << name << '\n';
        if (ok) ++passed;
        else ++failed;
    };

    const vector<DayRecord> mixed = {
        {"2026-08-22", "S001", 100, 20, 100, 100, 0},
        {"2026-08-21", "S002", 100, 20, 100, 100, 0},
        {"2026-08-20", "S001", 100, 20, 100, 100, 0},
        {"2026-08-19", "S002", 100, 20, 100, 100, 0},
        {"2026-08-25", "S001", 100, 20, 100, 100, 0}
    };

    vector<DayRecord> days = filterStoreDays(mixed, "S001");
    check(days.size() == 3 && days[0].store_id == "S001" &&
          days[1].store_id == "S001" && days[2].store_id == "S001",
          "T07-01 filter selected store");

    sortDaysByDate(days);
    check(days.size() == 3 && days[0].date == "2026-08-20" &&
          days[1].date == "2026-08-22" && days[2].date == "2026-08-25",
          "T07-02 sort dates ascending");
    check(mixed[0].date == "2026-08-22" && mixed[1].store_id == "S002",
          "T07-03 filtering and sorting preserve original input");

    const int right = static_cast<int>(days.size()) - 1;
    check(findDay(days, "2026-08-20", 0, right) == 0 &&
          findDay(days, "2026-08-22", 0, right) == 1 &&
          findDay(days, "2026-08-25", 0, right) == 2,
          "T07-04 recursive search first middle last");
    check(findDay(days, "2026-08-21", 0, right) == -1 &&
          findDay(days, "2026-08-01", 0, right) == -1 &&
          findDay(days, "2026-08-30", 0, right) == -1,
          "T07-05 missing dates return minus one");

    const int selected = findDay(days, "2026-08-22", 0, right);
    const int previous = previousDay(days, selected);
    check(previous == 0 && days[previous].date == "2026-08-20",
          "T07-06 previous available date skips calendar gaps and other stores");
    check(previousDay(days, 0) == -1 && previousDay(days, -1) == -1 &&
          previousDay(days, 99) == -1,
          "T07-07 first day and invalid indices have no previous day");

    vector<DayRecord> empty = filterStoreDays(mixed, "UNKNOWN");
    sortDaysByDate(empty);
    check(empty.empty() && findDay(empty, "2026-08-20", 0, -1) == -1 &&
          previousDay(empty, -1) == -1,
          "T07-08 unknown store and empty vector are safe");

    vector<DayRecord> single{mixed[0]};
    sortDaysByDate(single);
    check(findDay(single, "2026-08-22", 0, 0) == 0 &&
          findDay(single, "2026-08-23", 0, 0) == -1 &&
          previousDay(single, 0) == -1,
          "T07-09 singleton vector is safe");

    vector<DayRecord> sample;
    const bool loaded = loadDailyStore("data/sample/daily_store.csv", sample);
    vector<DayRecord> sampleDays = filterStoreDays(sample, "S001");
    sortDaysByDate(sampleDays);
    const int sampleRight = static_cast<int>(sampleDays.size()) - 1;
    const int sampleIndex = findDay(sampleDays, "2026-08-21", 0, sampleRight);
    const int samplePrevious = previousDay(sampleDays, sampleIndex);
    check(loaded && sampleDays.size() == 3 && sampleIndex == 1 &&
          samplePrevious == 0 && sampleDays[samplePrevious].date == "2026-08-20",
          "T07-10 lecturer sample selected and previous date");

    vector<DayRecord> full;
    const bool fullLoaded = loadDailyStore("data/full/daily_store.csv", full);
    vector<DayRecord> fullDays = filterStoreDays(full, "S002");
    sortDaysByDate(fullDays);
    const int fullIndex = findDay(fullDays, "2026-08-19", 0,
                                 static_cast<int>(fullDays.size()) - 1);
    const int fullPrevious = previousDay(fullDays, fullIndex);
    check(fullLoaded && full.size() == 89 && fullDays.size() == 29 &&
          fullPrevious >= 0 && fullDays[fullPrevious].date == "2026-08-17",
          "T07-11 full S002 skips missing August 18");

    cout << "T07 RESULT: " << passed << " passed, " << failed << " failed\n";
    return failed == 0 ? 0 : 1;
}
