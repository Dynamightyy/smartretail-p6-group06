
#!/bin/bash

set -e

# Move to the repository root
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
cd "$ROOT"

echo "===== Building T12-T14 report tests ====="

mkdir -p bin

g++ -std=c++17 -Wall -Wextra \
    tests/report_tests.cpp \
    src/report.cpp \
    -o bin/report_tests.exe

echo ""
echo "===== Running T12-T14 report tests ====="

./bin/report_tests.exe
