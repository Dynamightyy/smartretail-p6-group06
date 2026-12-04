// Additional T08 tests; all production functions remain in src/main.cpp.
#define UNIT_TEST
#include "../src/main.cpp"
#include <cmath>

int t08Passed = 0;
int t08Failed = 0;

bool nearT08(double actual, double expected) {
    return std::fabs(actual - expected) < 1e-8;
}

void checkT08(bool ok, const string& name) {
    cout << (ok ? "PASS " : "FAIL ") << name << '\n';
    if (ok) ++t08Passed;
    else ++t08Failed;
}

DayComparison selectT08(const vector<DayRecord>& records,
                         const string& storeId, const string& date) {
    vector<DayRecord> days = filterStoreDays(records, storeId);
    sortDaysByDate(days);
    int selected = findDay(days, date, 0,
                           static_cast<int>(days.size()) - 1);
    return compareDays(days, selected);
}

int main() {
    vector<DayRecord> sample;
    bool sampleLoaded = loadDailyStore("data/sample/daily_store.csv", sample);
    DayComparison s21 = selectT08(sample, "S001", "2026-08-21");
    checkT08(sampleLoaded && sample.size() == 3 && s21.currentFound &&
             s21.hasPrevious && s21.currentDate == "2026-08-21" &&
             s21.previousDate == "2026-08-20" &&
             nearT08(s21.currentKPI.conversion, 15.0) &&
             nearT08(s21.previousKPI.conversion, 62.0 / 3.0) &&
             nearT08(s21.currentKPI.targetAchievement, 71.0) &&
             nearT08(s21.previousKPI.targetAchievement, 82.5) &&
             s21.currentStockouts == 5 && s21.previousStockouts == 3,
             "T08-01 sample current and previous metrics");
    checkT08(s21.conversionChangeValid &&
             nearT08(s21.conversionChangePts, -17.0 / 3.0) &&
             nearT08(s21.targetChangePts, -11.5),
             "T08-02 sample differences use unrounded percentage points");

    DayComparison s22 = selectT08(sample, "S001", "2026-08-22");
    checkT08(s22.hasPrevious && s22.previousDate == "2026-08-21" &&
             s22.conversionChangeValid &&
             nearT08(s22.conversionChangePts, 10.0) &&
             nearT08(s22.targetChangePts, 37.0),
             "T08-03 positive changes on the next sample day");
    DayComparison first = selectT08(sample, "S001", "2026-08-20");
    checkT08(first.currentFound && !first.hasPrevious &&
             !first.conversionChangeValid &&
             nearT08(first.currentKPI.conversion, 62.0 / 3.0),
             "T08-04 first day keeps current KPIs without inventing a comparison");

    DayComparison unknown = selectT08(sample, "UNKNOWN", "2026-08-21");
    DayComparison absent = selectT08(sample, "S001", "2026-08-30");
    checkT08(!unknown.currentFound && !unknown.hasPrevious &&
             !absent.currentFound && !absent.hasPrevious,
             "T08-05 unknown store and missing date are safe");
    vector<DayRecord> empty;
    checkT08(!compareDays(empty, 0).currentFound &&
             !compareDays(sample, -1).currentFound &&
             !compareDays(sample, 99).currentFound,
             "T08-06 empty input and invalid indices are safe");

    vector<DayRecord> mixed = {
        {"2026-08-22", "S001", 100, 25, 80, 100, 5},
        {"2026-08-21", "S002", 100, 90, 10, 100, 9},
        {"2026-08-20", "S001", 100, 20, 70, 100, 3}
    };
    DayComparison gap = selectT08(mixed, "S001", "2026-08-22");
    checkT08(gap.hasPrevious && gap.previousDate == "2026-08-20" &&
             nearT08(gap.conversionChangePts, 5.0) &&
             nearT08(gap.targetChangePts, 10.0),
             "T08-07 gaps and interleaved stores use the previous available store day");

    vector<DayRecord> zeroCurrent = {
        {"2026-08-20", "S001", 100, 20, 80, 100, 3},
        {"2026-08-21", "S001", 0, 0, 50, 100, 0}
    };
    DayComparison zc = compareDays(zeroCurrent, 1);
    checkT08(zc.hasPrevious && !zc.currentKPI.conversionValid &&
             zc.previousKPI.conversionValid && !zc.conversionChangeValid &&
             nearT08(zc.targetChangePts, -30.0),
             "T08-08 current zero visitors makes conversion change unavailable");
    vector<DayRecord> zeroPrevious = {
        {"2026-08-20", "S001", 0, 0, 50, 100, 0},
        {"2026-08-21", "S001", 100, 20, 90, 100, 0}
    };
    DayComparison zp = compareDays(zeroPrevious, 1);
    checkT08(zp.hasPrevious && zp.currentKPI.conversionValid &&
             !zp.previousKPI.conversionValid && !zp.conversionChangeValid &&
             nearT08(zp.targetChangePts, 40.0),
             "T08-09 previous zero visitors still permits target comparison");
    vector<DayRecord> bothZero = {
        {"2026-08-20", "S001", 0, 0, 40, 100, 0},
        {"2026-08-21", "S001", 0, 0, 50, 100, 0}
    };
    DayComparison bz = compareDays(bothZero, 1);
    checkT08(bz.hasPrevious && !bz.conversionChangeValid &&
             nearT08(bz.targetChangePts, 10.0),
             "T08-10 both zero-visitor days avoid division by zero");
    vector<DayRecord> noOrders = zeroCurrent;
    noOrders[1].visitors = 100;
    DayComparison no = compareDays(noOrders, 1);
    checkT08(no.currentKPI.conversionValid && no.conversionChangeValid &&
             nearT08(no.currentKPI.conversion, 0.0) &&
             nearT08(no.conversionChangePts, -20.0),
             "T08-11 zero orders is valid zero conversion rather than n-a");

    vector<DayRecord> equal = {
        {"2026-08-20", "S001", 100, 20, 80, 100, 3},
        {"2026-08-21", "S001", 200, 40, 160, 200, 3}
    };
    DayComparison eq = compareDays(equal, 1);
    checkT08(eq.hasPrevious && eq.conversionChangeValid &&
             nearT08(eq.conversionChangePts, 0.0) &&
             nearT08(eq.targetChangePts, 0.0),
             "T08-12 equal KPIs give valid zero changes");

    vector<DayRecord> full;
    bool fullLoaded = loadDailyStore("data/full/daily_store.csv", full);
    DayComparison fg = selectT08(full, "S002", "2026-08-19");
    checkT08(fullLoaded && full.size() == 89 && fg.hasPrevious &&
             fg.previousDate == "2026-08-17" && fg.conversionChangeValid &&
             nearT08(fg.conversionChangePts, 65.0 / 12.0) &&
             nearT08(fg.targetChangePts, 39900001.0 / 950000.0),
             "T08-13 lecturer full data preserves the August 18 gap and exact VND inputs");

    vector<DayRecord> changedTarget = {
        {"2026-08-20", "S001", 100, 30, 100000000, 200000000, 0},
        {"2026-08-21", "S001", 100, 20, 120000000, 100000000, 0}
    };
    DayComparison ct = compareDays(changedTarget, 1);
    checkT08(ct.conversionChangeValid &&
             nearT08(ct.conversionChangePts, -10.0) &&
             nearT08(ct.targetChangePts, 70.0),
             "T08-14 each day uses its own target revenue");
    vector<DayRecord> large = {
        {"2026-08-20", "S001", 100, 20, 9000000000000LL, 10000000000000LL, 0},
        {"2026-08-21", "S001", 100, 20, 9500000000000LL, 10000000000000LL, 0}
    };
    DayComparison lg = compareDays(large, 1);
    checkT08(lg.hasPrevious && nearT08(lg.targetChangePts, 5.0),
             "T08-15 revenue larger than 32-bit integer range remains correct");

    cout << "T08 RESULT: " << t08Passed << " passed, " << t08Failed << " failed\n";
    return t08Failed == 0 ? 0 : 1;
}
