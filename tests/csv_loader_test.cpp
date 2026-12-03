#define main smartretail_program_main
#include "../src/main.cpp"
#undef main

int main(int argc, char* argv[]) {
    if (argc != 2) {
        cerr << "Usage: csv_loader_test <csv_path>\n";
        return 2;
    }

    vector<DayRecord> records;
    bool loaded = loadDailyStore(argv[1], records);

    cout << "Loader returned: "
         << (loaded ? "true" : "false") << '\n';

    cout << "Valid records: " << records.size() << '\n';

    return 0;
}