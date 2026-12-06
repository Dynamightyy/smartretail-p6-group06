#!/bin/bash
# Build and run every test driver from the repository root.
# test_*.cpp also picks up test drivers added by later PRs.
set -e

ROOT="$(cd "$(dirname "$0")/.." && pwd)"
cd "$ROOT"
mkdir -p bin

for test in tests/report_tests.cpp tests/T07-date-processing-test.cpp \
            tests/T08-compare-days-test.cpp tests/test_*.cpp; do
    name="$(basename "$test" .cpp)"
    echo ""
    echo "===== $name ====="
    g++ -std=c++17 -Wall -Wextra -Wpedantic "$test" -o "bin/$name.exe"
    "./bin/$name.exe"
done

echo ""
echo "All test drivers passed."
