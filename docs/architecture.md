# System Architecture — SmartRetail P3

## 1. Overall Program Flow

1. Parse and validate command-line arguments via `parseArgs(argc, argv, dataFolder, sessionId, K)`.
   - If argument count is invalid or `K <= 0`, print usage/error to `cerr` and exit with status `1`.
2. Load the 4 CSV files sequentially (`products.csv`, `customer_events.csv`, `identity_links.csv`, `transactions.csv`):
   - If any file cannot be opened, print `ERROR: cannot open file ...` to `cerr` and exit with status `1`.
   - Skip blank lines and malformed rows with line-numbered warnings via `warnLine()` to `cerr`.
3. Print the `IDENTITY MATCHING` summary via `printIdentitySummary(sessions, links)` (handling `totalSessions == 0` without division by zero).
4. *(M3 Pipeline)* For each target session, infer preferences (`T07: inferPreference()`), filter/score catalogue (`T08: evaluateCatalogue()`), sort Top-K recommendations (`T09: sortRecommendations()`), and print the session report (`T10: printSessionReport()`).

## 2. Core Function Flowchart & Pseudocode

- **Core Function (`T07`):** `inferPreference()` + `mostFrequentValue()`
- **Flowchart & Pseudocode:** [`docs/flowcharts/T07-infer-preference.md`](flowcharts/T07-infer-preference.md) and [`docs/flowcharts/T07-infer-preference.png`](flowcharts/T07-infer-preference.png)
- **Task Flowcharts:**
  - `T02`: [`docs/flowcharts/T02-load-products.md`](flowcharts/T02-load-products.md)
  - `T03`: [`docs/flowcharts/T03-load-events.md`](flowcharts/T03-load-events.md)
  - `T04`: [`docs/flowcharts/T04-load-links-tx.md`](flowcharts/T04-load-links-tx.md)
  - `T05`: [`docs/flowcharts/T05-args-identity-summary.md`](flowcharts/T05-args-identity-summary.md)

## 3. Function Call Tree & Data Structs

### Call Tree
```text
main
├── parseArgs
├── loadProducts
│   ├── trim / splitCsv
│   ├── parsePrice / parseRating / isAllDigits
│   ├── findProductLinear
│   ├── warnLine
│   └── sortProductsById
├── loadEvents
│   ├── trim / splitCsv / validTime
│   ├── findProduct -> findProductBinary (recursive)
│   ├── findOrCreateSession
│   └── warnLine
├── loadIdentityLinks
│   ├── trim / splitCsv
│   ├── sessionExists
│   ├── findLink
│   └── warnLine
├── loadTransactions
│   ├── trim / splitCsv
│   ├── parsePositiveInt / parseNonNegativeAmount
│   ├── findProduct -> findProductBinary (recursive)
│   └── warnLine
├── printIdentitySummary
├── inferPreference (T07)
│   ├── findLink
│   ├── findProduct -> findProductBinary
│   └── mostFrequentValue
├── evaluateCatalogue (T08)
│   └── scoreProduct
├── topK (T09)
│   └── sortRecommendations
│       └── comesBefore
└── printSessionReport (T10)
    ├── joinLabels
    │   └── productLabel
    │       └── findProduct -> findProductBinary
    ├── formatCurrency
    ├── joinReasons
    └── joinIds
    ```

### Shared Structs (`src/main.cpp`)

| Struct | Fields | Used In |
| :--- | :--- | :--- |
| `Product` | `id`, `name`, `category`, `brand`, `long long price`, `int ratingTenths` | `loadProducts`, `findProductBinary`, `loadTransactions`, `T07`–`T10` |
| `Event` | `sessionId`, `timestamp`, `type`, `productId` | `loadEvents` |
| `Link` | `sessionId`, `customerId`, `linkedAt`, `source` | `loadIdentityLinks`, `findLink`, `printIdentitySummary`, `T07` |
| `Transaction` | `id`, `customerId`, `productId`, `int quantity`, `long long totalAmount` | `loadTransactions`, `T07` |
| `Preference` | `category`, `brand`, `long long budget` *(+ `branch`, `sourceIds` in T07)* | `T07`, `T08`, `T10` |
| `Recommendation` | `Product product`, `int score`, `vector<string> reasons` | `T08`, `T09`, `T10` |
| `Session` | `id`, `vector<string> viewedIds` | `loadEvents`, `findOrCreateSession`, `loadIdentityLinks`, `printIdentitySummary`, `T07` |

## 4. Input / Output & Project Boundaries

- **Inputs (4 CSV files in `<data_folder>`):** `products.csv`, `customer_events.csv`, `identity_links.csv`, `transactions.csv`.
- **Outputs:** `stdout` (`Loaded ...` summary, `IDENTITY MATCHING` block, and per-session Top-K reports) and `stderr` (`ERROR:` / `WARNING:` diagnostics).
- **What This Project Does NOT Do (Boundary):**
  - Uses **only** `identity_links.csv` to link sessions to known customers.
  - Does **not** generate synthetic customer events.
  - Does **not** compute inventory levels, restock alerts, or purchase orders.
  - Does **not** read any files outside the 4 specified CSV datasets.

## 5. Algorithms Used

- **Sorting (`sortProductsById`, `T09`):** Hand-written **Selection Sort** (and Bubble/Selection Sort for Top-K recommendations) without `std::sort`, satisfying Session 1–7 constraints.
- **Searching (`findProductBinary`):** **Recursive Binary Search** on `products` sorted ascending by `id` ($O(\log n)$ lookup during event/transaction validation and scoring), plus linear scan `findLink` / `findOrCreateSession  on small session/link vectors.
- **Integer Arithmetic:** Prices and budgets use `long long` (VND), ratings use `ratingTenths` (`4.5 -> 45`), and the 80% budget rule uses `price * 10 <= budget * 8` to avoid floating-point rounding errors.
