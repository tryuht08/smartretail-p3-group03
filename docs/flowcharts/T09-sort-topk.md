# T09 — Sort Recommendations and Top-K

**Member:** Minh Anh  
**Functions:** `comesBefore()`, `sortRecommendations()`, `topK()`  
**Algorithm:** Bubble Sort (no `std::sort`)

## 1. Purpose

Sort product recommendations by priority and return the best **K** products. The default value is **K = 3**.

T09 does **not** calculate product scores. It receives a `vector<Recommendation>` whose products and scores have already been prepared (by T08 when the full project is integrated).

Each `Recommendation` uses the group's existing structure:

- `product`: a `Product` containing `id`, `price`, and `ratingTenths`.
- `score`: the recommendation score.
- `reasons`: the reasons for the score; T09 keeps them unchanged.

## 2. Ranking rules

Apply these rules **in order** when comparing recommendations `a` and `b`:

1. **Higher score first:** `a.score > b.score`.
2. **Higher rating first** if scores are equal: `a.product.ratingTenths > b.product.ratingTenths`.
3. **Lower price first** if scores and ratings are equal: `a.product.price < b.product.price`.
4. **Smaller product ID first** (lexicographical order) if everything above is equal: `a.product.id < b.product.id`.

## 3. Pseudocode

### 3.1 `comesBefore(a, b)`

**Input:** Two recommendations `a` and `b`.  
**Output:** `true` if `a` should be placed before `b`; otherwise `false`.

```text
FUNCTION comesBefore(a, b)
    IF a.score != b.score THEN
        RETURN a.score > b.score
    END IF

    IF a.product.ratingTenths != b.product.ratingTenths THEN
        RETURN a.product.ratingTenths > b.product.ratingTenths
    END IF

    IF a.product.price != b.product.price THEN
        RETURN a.product.price < b.product.price
    END IF

    RETURN a.product.id < b.product.id
END FUNCTION
```

### 3.2 `sortRecommendations(recommendations)`

**Input:** A list of recommendations.  
**Output:** The same list, sorted in place using **Bubble Sort**.

```text
FUNCTION sortRecommendations(recommendations)
    n = number of recommendations

    FOR i FROM 0 TO n - 2
        swapped = false

        FOR j FROM 0 TO n - i - 2
            IF comesBefore(recommendations[j + 1], recommendations[j]) THEN
                temp = recommendations[j]
                recommendations[j] = recommendations[j + 1]
                recommendations[j + 1] = temp
                swapped = true
            END IF
        END FOR

        IF swapped == false THEN
            BREAK
        END IF
    END FOR
END FUNCTION
```

The `swapped` flag stops the sorting process early when no elements need to be swapped.

### 3.3 `topK(recommendations, k = 3)`

**Input:** A list of recommendations and an optional integer `k` (default `3`).  
**Output:** A new list containing up to K top-ranked recommendations. The original list is not changed.

```text
FUNCTION topK(recommendations, k = 3)
    CREATE an empty result list

    IF k <= 0 THEN
        RETURN result
    END IF

    COPY recommendations into sorted
    CALL sortRecommendations(sorted)

    count = k
    IF count > number of items in sorted THEN
        count = number of items in sorted
    END IF

    FOR i FROM 0 TO count - 1
        ADD sorted[i] TO result
    END FOR

    RETURN result
END FUNCTION
```

## 4. Special cases

| Case | Expected behavior |
| --- | --- |
| Empty recommendation list | Return an empty Top-K list without errors |
| `k = 0` or `k < 0` | Return an empty list |
| `k` greater than the list size | Return all available recommendations in ranked order |
| Equal scores | Compare ratings, then prices, then product IDs |
| Already sorted list | Bubble Sort can stop early |
| Calling `topK()` | The original recommendations remain unchanged |

## 5. Integration and testing notes

- This task uses **Bubble Sort written manually**. Do **not** use `std::sort`.
- The three T09 functions are independent of T08's implementation. When T08 is ready, pass its scored `vector<Recommendation>` to `topK(recommendations)` or `topK(recommendations, k)`.
- Before T08 is available, a standalone `main()` can compile T09 and check the empty-list case. **An empty list cannot verify the four ranking rules**; those rules require recommendations with known scores.
- Do **not** copy the temporary standalone `main()` into the group `src/main.cpp`, which already has its own `main()`.

## 6. Flowchart

![T09 flowchart: comesBefore, sortRecommendations, topK](T09-sort-topk.drawio.png)

**Required files for the T09 pull request:**

```text
src/main.cpp
docs/flowcharts/T09-sort-topk.md
docs/flowcharts/T09-sort-topk.drawio.png
```
