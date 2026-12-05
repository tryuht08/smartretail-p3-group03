# T08 - Product Scoring and Catalogue Evaluation

## 1. Task Description

This task implements two functions:

- `scoreProduct()`: Calculates the recommendation score of a product and records the reasons for the score.
- `evaluateCatalogue()`: Filters products based on the customer's budget and evaluates eligible products.

## 2. Scoring Rules

| Condition | Score |
|---|---:|
| Same preferred category | +3 |
| Same preferred brand | +3 |
| Rating >= 4.5 | +2 |
| Price <= 80% of budget | +2 |
| Maximum possible score | 10 |

Products with a price greater than the customer's budget are excluded from the recommendation list.

## 3. Function: scoreProduct()

### Flowchart

![scoreProduct Flowchart](T08-score-product.drawio.png)

### Pseudocode

```text
FUNCTION scoreProduct(product, preference, reasons)

    SET score = 0
    CLEAR reasons

    IF preferred category is not empty
       AND product category equals preferred category THEN
        ADD 3 to score
        ADD "same category +3" to reasons
    END IF

    IF preferred brand is not empty
       AND product brand equals preferred brand THEN
        ADD 3 to score
        ADD "same brand +3" to reasons
    END IF

    IF product.ratingTenths >= 45 THEN
        ADD 2 to score

        SET wholePart = product.ratingTenths DIV 10
        SET decimalPart = product.ratingTenths MOD 10

        ADD "rating " + wholePart + "." +
            decimalPart + " +2" to reasons
    END IF

    IF product.price * 10 <= preference.budget * 8 THEN
        ADD 2 to score
        ADD "low price +2" to reasons
    END IF

    RETURN score

END FUNCTION
```

## 4. Function: evaluateCatalogue()

### Flowchart

![evaluateCatalogue Flowchart](T08-evaluate-catalogue.drawio.png)

### Pseudocode

```text
FUNCTION evaluateCatalogue(products, preference,
                           recommendations, excluded)

    CLEAR recommendations
    CLEAR excluded

    FOR i = 0 TO products.size() - 1

        IF products[i].price > preference.budget THEN

            ADD products[i] to excluded

        ELSE

            CREATE Recommendation rec

            SET rec.product = products[i]

            SET rec.score = scoreProduct(
                rec.product, preference, rec.reasons
            )

            ADD rec to recommendations

        END IF

    END FOR

END FUNCTION
```

## 5. Testing and Verification

The implementation was compiled using C++17 with
-Wall and -Wextra enabled.

Test file: `tests/test_t08.cpp`

| Test Case | Result |
|---|---|
| TC01 | PASS |
| TC02 | PASS |
| TC03 | PASS |
| TC04 | PASS |
| TC05 | PASS |
| TC06 | PASS |
| TC07 | PASS |
| TC08 | PASS |
| TC09 | PASS |
| TC10 | PASS |
| TC11 | PASS |
| TC12 | PASS |

Final result: All 12 T08 test cases passed.

## 6. AI Usage Disclosure

Used ChatGPT for C++17 product scoring logic,
budget-based catalogue filtering, edge-case test
design, and flowchart and pseudocode preparation
for T08; the implementation was compiled and all
12 test cases were verified locally.