# T10 - Currency Formatting and Session Report

## 1. formatCurrency()

### Purpose

Convert a non-negative amount in VND into text with a comma after every
3 digits, e.g. `2280000` becomes `"2,280,000"`.

### Flowchart

![formatCurrency Flowchart](T10-format-currency.drawio.png)

### Pseudocode

```text
FUNCTION formatCurrency(amount)

    IF amount == 0 THEN
        RETURN "0"
    END IF

    digits = ""
    result = ""
    count = 0

    WHILE amount > 0 DO
        digits = char('0' + amount % 10) + digits
        amount = amount / 10
    END WHILE

    i = SIZE(digits) - 1

    WHILE i >= 0 DO
        IF count > 0 AND count % 3 == 0 THEN
            result = "," + result
        END IF
        result = digits[i] + result
        count = count + 1
        i = i - 1
    END WHILE

    RETURN result

END FUNCTION
```

## 2. printSessionReport()

### Purpose

Print the report of one session: the chosen branch (a)/(b)/(c), the products
used for the inference, the inferred preference and budget, the Top-K
recommendations with their score and reasons (Extension), and the products
excluded because they cost more than the budget (Extension).

### Flowchart

![printSessionReport Flowchart](T10-session-report.drawio.png)

### Pseudocode

```text
FUNCTION printSessionReport(sessionId, customerId, branch, sourceIds,
                            pref, top, excluded, products, K)

    IF branch == 'a' THEN
        title = "IDENTIFIED " + customerId + " -> preference from purchase history"
        listName = "Purchased: "
    ELSE IF branch == 'b' THEN
        IF customerId is empty OR customerId == "GUEST" THEN
            who = "ANONYMOUS"
        ELSE
            who = "IDENTIFIED " + customerId + " (no purchases)"
        END IF
        title = who + " -> fallback to session views"
        listName = "Viewed: "
    ELSE
        title = "no purchase or view data -> recommend by rating"
        listName = "Used for inference: none"
    END IF

    PRINT "SESSION " + sessionId + "  [BRANCH (" + branch + "): " + title + "]"
    PRINT listName + joinLabels(sourceIds, products)

    PRINT "Inferred: category = " + pref.category          // "(none)" when empty
          + " | brand = " + pref.brand                     // "(none)" when empty
          + " | budget = " + formatCurrency(pref.budget)
    PRINT "TOP " + K + " RECOMMENDATIONS"

    i = 0
    WHILE i < SIZE(top) DO
        PRINT i + 1, ". ", top[i].product.id + " " + top[i].product.name,
              top[i].score, "/10   ", joinReasons(top[i].reasons)
        i = i + 1
    END WHILE

    PRINT "Excluded (over budget): " + SIZE(excluded) + " products"
          + joinIds(excluded)

END FUNCTION
```

### Helper functions

| Function | Input -> Output |
| :--- | :--- |
| `productLabel(products, id)` | `"P005"` -> `"P005 Nike Revolution 7"` (just the id if the product is unknown) |
| `joinLabels(ids, products)` | `["P002","P006"]` -> `"P002 Adidas Ultraboost 5, P006 Adidas Duramo SL"` |
| `joinReasons(reasons)` | `["same category +3","same brand +3"]` -> `"same category +3, same brand +3"` |
| `joinIds(items)` | excluded products -> `" (P001, P002)"`, or `""` when the list is empty |
