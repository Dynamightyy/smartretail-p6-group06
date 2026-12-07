# T19 — Presentation Script (English)

**Project:** SmartRetail P6 — Store Intelligence & Alert Engine  
**Group:** 06  
**Suggested timing:** 5–6 minutes for slides, approximately 3 minutes for the live demo. Assign speakers within the group.

## Slide 1 — Introduction

“Good morning, everyone. We are Group 06. Our project is SmartRetail P6, a Store Intelligence and Alert Engine developed as a C++17 console application. It turns daily store data into useful performance indicators, alerts and proposed actions.”

## Slide 2 — Problem and scope

“Store managers may have data about visitors, orders, revenue and stockouts, but raw numbers do not immediately reveal operational problems. Our project is a rule-based decision-support tool. It reports performance, highlights risks and proposes actions that remain pending manager approval. We do not claim to use machine learning or automatically approve actions.”

## Slide 3 — Architecture

“The workflow has four stages. First, the program reads the CSV file, validates its fields and skips invalid rows with warnings. Second, it calculates conversion and target achievement and finds the previous available store date. Third, it evaluates alert rules, sorts alerts by severity and proposes actions. Finally, it prints the daily report, trend and summary. Representative C++ functions include calculateKPI(), compareDays(), printReport(), printTrend() and printSummary(). This is the logical workflow of our integrated program.”

## Slide 4 — Core metrics

“Conversion rate is orders divided by visitors, multiplied by 100. Target achievement is revenue divided by target revenue, multiplied by 100. If there are zero visitors, conversion is shown as not available, avoiding division by zero. For day-to-day comparison, we use the previous available record for that store, not necessarily the previous calendar day.”

## Slide 5 — Real sample: alerts

“Here is a shortened excerpt from the actual sample run for store S001 on August 21. The slide omits some console details for readability. Conversion is 15 percent, target achievement is 71 percent, and five products are out of stock. The engine raises two HIGH alerts — Inventory Issue and Low Conversion — and one MEDIUM alert for Sales Below Target. It proposes restocking, reviewing customer engagement and adding staff support. All three remain PENDING.”

## Slide 6 — Real sample: trend and summary

“This slide shows a shortened trend and summary excerpt, omitting the Stockout column and abbreviating some dates. The trend covers three available days in the sample dataset. Conversion drops from 20.67 percent to 15 percent and then rises to 25 percent. The summary reports one day with HIGH alerts out of three, the lowest conversion on August 21, and a one-day longest alert streak. These outputs give a broader view than a single-day report.”

## Slide 7 — Boundaries and error handling

“We also checked important edge cases. At exactly 20 percent conversion and 80 percent target achievement, with three stockouts, the selected case produces no alerts. Invalid rows in the full CSV generate warnings, while valid rows continue to be processed. An empty dataset produces a clear error message and an expected exit code of one rather than a crash.”

## Slide 8 — Testing evidence

“The T18 documentation records eight passing scenarios and zero failures: TC01, TC02, TC03, TC04a, TC04b, TC05, TC06 and TC07. We checked numerical results, alert order, warnings and error handling against the documented functional expectations. We are not claiming that every Expected and Actual text file is identical character for character. The test commands and captured outputs are documented in the repository's testing files.”

## Slide 9 — Live demonstration

“Next, we will demonstrate three cases: the normal sample report, a boundary case with no alerts, and the empty-dataset error. If time allows, we can also show how two HIGH alerts are ordered consistently.”

**Transition to terminal:** “We are running these commands from the root of the SmartRetail P6 repository using the compiled C++17 application.”

**Normal demo:** “The sample report shows the KPIs, three prioritized alerts and three pending actions. Below them are the trend and summary.”

**Boundary demo:** “These values are exactly at the thresholds, so the system correctly displays no alerts. We will focus on the report header and the No alerts line rather than read the full 29-day trend.”

**Empty-data demo:** “The program rejects the empty dataset with an error and an expected nonzero exit code. It does not crash.”

## Slide 10 — Conclusion

“To conclude, SmartRetail P6 combines CSV validation, KPI calculations, date comparison, prioritized alerts, proposed actions, trend and summary in one console workflow. Our recorded tests and local demonstrations support the behavior we have presented. Thank you for listening. We welcome your questions.”

## Likely Q&A

**Q: Why does the program display `n/a` for zero visitors?**  
A: “Conversion requires division by the visitor count. When visitors are zero, the percentage is undefined, so the program avoids division by zero.”

**Q: Why do some full-dataset runs show warnings but still produce a report?**  
A: “Invalid rows are skipped, while valid rows remain available for calculations and reporting.”

**Q: Does PASS mean the output text matches Expected byte for byte?**  
A: “No. The checks are functional: numeric results, alert order, warnings and error behavior were compared with the documented criteria.”

**Q: Are proposed actions automatically executed?**  
A: “No. They remain PENDING until manager approval.”

**Q: Why does an empty dataset return exit code one?**  
A: “It signals that the program could not proceed with valid records. This is intentional error handling.”
