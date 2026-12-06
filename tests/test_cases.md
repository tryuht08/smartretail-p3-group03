# P3 – Test Cases

## Required Test Cases

The expected results are derived independently from the project specification and the provided CSV datasets.

| ID | Scenario | Input (command) | Expected | Actual | Pass/Fail |
|---|---|---|---|---|---|
| TC01 | Normal execution on sample data | `bin/p3 data/sample` | Identity matching and session recommendations match Section 6 of the project brief. | Pending | Pending |
| TC02 | Identity matching on full data | `bin/p3 data/full` | 120 total sessions, 48 linked sessions, and a 40.00% identity match rate. | Pending | Pending |
| TC03 | Identified customer without purchase history | `bin/p3 data/full ANON-9100 3` | Customer C081; Branch (b); Running Shoes; Asics; budget 4,300,000 VND. | Pending | Pending |
| TC04 | Invalid CSV records | `bin/p3 data/full` and `bin/p3 data/edge/dirty` | Invalid records are skipped with warnings. Valid records are processed normally. | Pending | Pending |
| TC05 | Empty dataset and division by zero | `bin/p3 data/edge/empty` | Zero sessions, zero linked sessions, 0.00% identity match rate, no crash. | Pending | Pending |
| TC06 | Conflicting identity links and GUEST transactions | `bin/p3 data/full` | Keep ANON-8821 linked to C001. Ignore the conflicting link to C077. GUEST transactions do not influence preference inference. | Pending | Pending |
| TC07 | Equal scores and hard budget constraint | `bin/p3 data/full ANON-9100 3` | Top 3: P039, P009, P010, each scoring 8/10. Products exceeding 4,300,000 VND are excluded. | Pending | Pending |

## Additional Test Cases

| ID | Scenario | Input (command) | Expected | Actual | Pass/Fail |
|---|---|---|---|---|---|
| TC08 | Product price equals budget | `bin/p3 data/full ANON-9100 3` | P010 remains eligible because its price equals the inferred budget. | Pending | Pending |
| TC09 | No purchase history and no VIEW events | `bin/p3 data/edge/dirty X1 3` | Branch (c); no preferred category or brand; budget 3,590,000 VND; P001 scores 2/10. | Pending | Pending |
| TC10 | Unknown session ID | `bin/p3 data/sample UNKNOWN` | A clear session-not-found message is displayed without crashing. | Pending | Pending |

## Testing Notes

- Expected results are prepared during T11.
- Actual results and Pass/Fail statuses will be recorded during T12 after integration.
- Detailed expected results are stored in `tests/expected/`.
- The original CSV datasets must not be modified.