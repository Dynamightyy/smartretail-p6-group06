# T19 — Final Presentation Script (English)

**Project:** SmartRetail P6 — Store Intelligence & Alert Engine  
**Group:** 06  
**Slide count:** 10  
**Timing:** Approximately 6–7 minutes for slides and 3 minutes for live demo. Assign speakers within the group.

## Slide 1 — Introduction
“Good morning. We are Group 06. Our SmartRetail P6 project is a C++17 console application that transforms daily store records into KPIs, prioritized alerts, proposed actions, trend information and a store summary.”

## Slide 2 — Input, output and boundaries
“The input is a daily_store.csv file with date, store ID, visitors, orders, revenue, target revenue and stockout count. The output is a daily report, alerts, proposed actions, TREND and SUMMARY. Importantly, this is decision support, not automatic store management. It does not approve actions or calculate how many items to reorder. All proposed actions remain PENDING for a manager.”

## Slide 3 — Main program flowchart (T22)
“This flowchart is condensed from our T22 overall `main()` diagram. The program first checks the command-line argument count; invalid arguments terminate with an error. It then loads and validates CSV data, filters the selected store, sorts records by date, and finds the selected day. If the CSV cannot be loaded, no store data exists, or the requested date is missing, the program returns an error. When the day exists, it prints the daily report and TREND; only after both succeed does it calculate and print SUMMARY. The successful path returns zero, while failure paths return one. The full T22 flowchart is available in `docs/flowcharts/`. Optional store and date arguments can use defaults.”

## Slide 4 — Functions and structs
Our main function coordinates the entire program. It first validates command-line arguments, loads CSV records, filters the selected store, and sorts its records by date.

Next, findDay locates the selected date. If the selected date is found, printReport generates the daily KPI report, alerts, and proposed actions. Then printTrend displays the store's daily trends.

Finally, calculateSummary computes the aggregate indicators, and printSummary displays the results.

The program uses four important data structures: DayRecord for daily store data, KPIResult for calculated KPIs, Alert for generated alerts, and StoreSummary for aggregate indicators.

If a required operation fails, the program returns 1. Otherwise, it completes successfully and returns 0.

## Slide 5 — Algorithm spotlight
Our program uses stable bubble sort to prioritize alerts by severity. HIGH alerts have severity 3, while MEDIUM alerts have severity 2.

The algorithm compares adjacent alerts and swaps them only when the first alert has lower severity than the next one.

Because alerts with equal severity are not swapped, their original order is preserved. The algorithm also stops early when no swaps occur during a pass.

This makes the alert ordering predictable and easy to explain.

## Slide 6 — Sample output
“For S001 on August 21, the conversion rate is 15%, target achievement is 71%, and five products are out of stock. The engine prints two HIGH alerts and one MEDIUM alert and proposes three PENDING actions. TREND compares August 20, 21 and 22. SUMMARY reports one HIGH-alert day out of three, lowest conversion on August 21 and a longest alert streak of one day. The slide shows selected excerpts, not the full console output.”

## Slide 7 — Dataset and error cases
“The sample case demonstrates normal behavior. In the full dataset, a boundary case at exactly 20% conversion, 80% target achievement and three stockouts produces no alerts. Invalid CSV rows can generate warnings while valid rows continue. The empty dataset returns a clear error with expected exit code one. Additional cases include a missing date and zero visitors, which displays conversion as n/a.”

## Slide 8 — Test evidence and demo
“The T18 documentation records eight functional PASS results and zero FAIL results: TC01, TC02, TC03, TC04a, TC04b, TC05, TC06 and TC07. Evidence is in tests/test_cases.md and the 16 stdout/stderr files in tests/actual/. We will demonstrate the sample case, exact-threshold case and empty-data case. PASS means matching expected functional behavior, not identical output character by character.”

## Slide 9 — Limitations and future work
“The program currently uses fixed rules and CSV input, not live point-of-sale integration or predictive analytics. It does not automatically execute actions or calculate replenishment quantities. Future work could include configurable thresholds, dashboards, database connections and manager-approved stock planning.”

## Slide 10 — Team and AI disclosure
“Lưu Thị Ly Ly led the team and worked on input validation. Trương Phạm Thu Hoài worked on KPIs, date processing and flowcharts. Đỗ Bích Thủy developed alert logic, severity sorting and proposed actions. Nguyễn Thanh Thảo worked on reporting, trend, summary, testing and presentation. For T19, we used ChatGPT by OpenAI to assist with slide drafting, layout refinement, flowchart explanations, presentation script preparation, and live demo documentation. AI assistance for other project components is declared separately in our README. We remain responsible for verifying the technical content and final submission. Thank you — we welcome questions.”

## Q&A preparation

**Does the program automatically reorder products?** No. It proposes actions for human review and does not compute replenishment quantities.

**Why does zero visitors show n/a?** Conversion is undefined when its denominator is zero.

**What does stable sorting mean?** Alerts with equal severity retain their prior relative order.

**Does PASS mean byte-for-byte identical output?** No. Results were compared against documented functional criteria.

**Where is the complete flowchart?** The T22 main() diagram in `docs/flowcharts/`; slide 3 is a readable condensed version.

**Verification note:** Before presenting, compare slide 4’s struct/function names and slide 5’s sorting explanation with the latest `src/main.cpp` on `main`. The supplied T22 diagram establishes the main workflow, but it does not alone prove the precise sorting implementation.
