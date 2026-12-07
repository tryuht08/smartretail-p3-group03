# P3 – Test Cases

## Required Test Cases

The expected results are derived independently from the project specification and the provided CSV datasets.

| ID | Scenario | Input (command) | Expected | Actual | Pass/Fail |
|---|---|---|---|---|---|
| TC01 | Normal execution on sample data | `bin/p3 data/sample` | Identity matching and session recommendations match Section 6 of the project brief. | Sample: 8 products, 21 events, 4 sessions, 2 links; four branches/budgets/Top-K lists matched T11 | PASS |
| TC02 | Identity matching on full data | `bin/p3 data/full` | 120 total sessions, 48 linked sessions, and a 40.00% identity match rate. | Full: 120 sessions, 48 links, 40.00% identity rate | PASS |
| TC03 | Identified customer without purchase history | `bin/p3 data/full ANON-9100 3` | Customer C081; Branch (b); Running Shoes; Asics; budget 4,300,000 VND. | ANON-9100: C081, branch b, Running Shoes, Asics, 4,300,000 VND | PASS |
| TC04 | Invalid CSV records | `bin/p3 data/full` and `bin/p3 data/edge/dirty` | Invalid records are skipped with warnings. Valid records are processed normally. | Malformed rows skipped; warning counts full=9, dirty=4; valid dirty product loaded | PASS |
| TC05 | Empty dataset and division by zero | `bin/p3 data/edge/empty` | Zero sessions, zero linked sessions, 0.00% identity match rate, no crash. | Empty: 0 sessions, 0 links, 0.00% identity rate, exit 0 | PASS |
| TC06 | Conflicting identity links and GUEST transactions | `bin/p3 data/full` | Keep ANON-8821 linked to C001. Ignore the conflicting link to C077. GUEST transactions do not influence preference inference. | First C001 link kept; GUEST purchases ignored in isolated branch b/c test | PASS |
| TC07 | Equal scores and hard budget constraint | `bin/p3 data/full ANON-9100 3` | Top 3: P039, P009, P010, each scoring 8/10. Products exceeding 4,300,000 VND are excluded. | Top-3 P039, P009, P010 (8/10); 4 over-budget products excluded | PASS |

## Additional Test Cases

| ID | Scenario | Input (command) | Expected | Actual | Pass/Fail |
|---|---|---|---|---|---|
| TC08 | Product price equals budget | `bin/p3 data/full ANON-9100 3` | P010 remains eligible because its price equals the inferred budget. | P010 price=4,300,000 exactly equals budget; retained in Top-3 | PASS |
| TC09 | No purchase history and no VIEW events | `bin/p3 data/edge/dirty X1 3` | Branch (c); no preferred category or brand; budget 3,590,000 VND; P001 scores 2/10. | X1 branch c; empty preferences; 3,590,000 VND; P001 score 2/10 | PASS |
| TC10 | Unknown session ID | `bin/p3 data/sample UNKNOWN` | A clear session-not-found message is displayed without crashing. | UNKNOWN session: clear not-found message; exit 0; no crash | PASS |

## Testing Notes

- Expected results are prepared during T11.
- Actual results and Pass/Fail statuses were recorded during T12 using GitHub Actions. All 10 test cases passed.
- Detailed expected results are stored in `tests/expected/`.
- The original CSV datasets must not be modified.

