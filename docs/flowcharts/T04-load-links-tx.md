# T04 - `loadIdentityLinks()`, `loadTransactions()`, and `findLink()`

## Flowcharts
- `T04-load-links-tx.drawio.png`
- `T04-load-transactions.drawio.png`

## Pseudocode

### `findLink(links, sessionId)`
1. For `i` from `0` to `links.size() - 1`:
   - If `links[i].sessionId == sessionId`, return `i`.
2. Return `-1`.

### `loadIdentityLinks(path, sessions, links)`
1. Clear `links` and open `path`.
2. If not open, print error to `cerr` and return `false`.
3. Read line by line (`lineNo++`); skip header (`lineNo == 1`) and blank lines.
4. Split line into `f` via `splitCsv(line, f)`.
5. If `f.size() != 4` or `f[0]`/`f[1]` is empty: call `warnLine()` and continue.
6. If `!sessionExists(sessions, f[0])`: call `warnLine()` and continue.
7. If `findLink(links, f[0]) != -1`: call `warnLine()` (keep first link) and continue.
8. Construct `Link` from `f[0..3]` and append to `links`.
9. Return `true`.

### `loadTransactions(path, products, transactions)`
1. Clear `transactions` and open `path`.
2. If not open, print error to `cerr` and return `false`.
3. Read line by line (`lineNo++`); skip header (`lineNo == 1`) and blank lines.
4. Split line into `f` via `splitCsv(line, f)`.
5. If `f.size() != 5` or `f[0]`/`f[1]`/`f[2]` is empty: call `warnLine()` and continue.
6. Parse `qty > 0` and `totalAmount >= 0`; if invalid, call `warnLine()` and continue.
7. If `findProduct(products, f[2]) == -1`: call `warnLine()` and continue.
8. Construct `Transaction` and append to `transactions`.
9. Return `true`.
