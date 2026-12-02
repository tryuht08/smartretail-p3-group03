# T02 - loadProducts(path, products) & findProductBinary(products, id, low, high)

## loadProducts

Input: path to `products.csv`.
Output: `products` sorted by `id` ascending; returns `false` only if the file cannot be opened.

![T02 loadProducts flowchart](T02-load-products.drawio.png)

Pseudocode:

    products.clear()
    open path
    IF cannot open THEN cerr ERROR; RETURN false
    lineNo = 0
    WHILE getline(in, line)
        lineNo = lineNo + 1
        IF lineNo == 1 OR trim(line) is empty THEN CONTINUE
        splitCsv(line, f)
        IF size(f) != 6                              THEN warnLine(path, lineNo, reason); CONTINUE
        IF f[0], f[1], f[2] or f[3] is empty         THEN warnLine(path, lineNo, reason); CONTINUE
        IF NOT parsePrice(f[4], price)               THEN warnLine(path, lineNo, reason); CONTINUE   // whole number > 0
        IF NOT parseRating(f[5], ratingTenths)       THEN warnLine(path, lineNo, reason); CONTINUE   // "4" or "4.6", max 5.0
        IF findProductLinear(products, f[0]) != -1   THEN warnLine(path, lineNo, reason); CONTINUE   // keep first
        p = Product(f[0], f[1], f[2], f[3], price, ratingTenths)
        products.push_back(p)
    sortProductsById(products)        // hand-written selection sort
    RETURN true

## findProductBinary (recursive)

Input: products sorted by `id`, target id, range `[low, high]`.
Output: index of the product, or `-1` if not found.

![T02 findProductBinary flowchart](T02-binary-search.drawio.png)

Pseudocode:

    FUNCTION findProductBinary(products, id, low, high)
        IF low > high THEN RETURN -1                          // not found
        mid = low + (high - low) / 2
        IF products[mid].id == id THEN RETURN mid             // found
        IF id < products[mid].id THEN RETURN findProductBinary(products, id, low, mid - 1)
        RETURN findProductBinary(products, id, mid + 1, high)

    FUNCTION findProduct(products, id)
        RETURN findProductBinary(products, id, 0, size(products) - 1)

## Expected results

| Dataset | Loaded | Warnings (cerr) |
| ----- | ----- | ----- |
| `data/sample` | 8 | none |
| `data/full` | 40 | line 42 invalid price `-100000`; line 43 expected 6 fields; line 44 duplicate `P005`; line 45 invalid rating `5.6` |
| `data/edge/empty` | 0 | none |
| `data/edge/dirty` | 1 | line 3 invalid price ``; line 4 invalid price `-5` |
