#define main project_main
#include "../src/main.cpp"
#undef main

#include <cassert>

int main() {

    Preference pref;
    pref.category = "Laptop";
    pref.brand = "ASUS";
    pref.budget = 20000000;

    vector<string> reasons;
    vector<Recommendation> recommendations;
    vector<Product> excluded;

    Product p1 = {"P001", "Product 1", "Laptop",
                  "ASUS", 15000000, 46};

    Product p2 = {"P002", "Product 2", "Laptop",
                  "Dell", 18000000, 44};

    Product p3 = {"P003", "Product 3", "Phone",
                  "ASUS", 18000000, 44};

    Product p4 = {"P004", "Product 4", "Phone",
                  "Samsung", 18000000, 45};

    Product p5 = {"P005", "Product 5", "Phone",
                  "Samsung", 15000000, 44};

    Product p6 = {"P006", "Product 6", "Phone",
                  "Samsung", 18000000, 44};

    Product p7 = {"P007", "Product 7", "Phone",
                  "Samsung", 16000000, 44};

    Product p8 = {"P008", "Product 8", "Laptop",
                  "ASUS", 20000000, 46};

    Product p9 = {"P009", "Product 9", "Laptop",
                  "ASUS", 20000001, 46};


    // TC01: Maximum score
assert(scoreProduct(p1, pref, reasons) == 10);
assert(reasons.size() == 4);

assert(reasons[0] == "same category +3");
assert(reasons[1] == "same brand +3");
assert(reasons[2] == "rating 4.6 +2");
assert(reasons[3] == "low price +2");

cout << "TC01: PASS\n";

    // TC02: Category only
assert(scoreProduct(p2, pref, reasons) == 3);
assert(reasons.size() == 1);
assert(reasons[0] == "same category +3");

cout << "TC02: PASS\n";

    // TC03: Brand only
assert(scoreProduct(p3, pref, reasons) == 3);
assert(reasons.size() == 1);
assert(reasons[0] == "same brand +3");

cout << "TC03: PASS\n";

    // TC04: Rating only
assert(scoreProduct(p4, pref, reasons) == 2);
assert(reasons.size() == 1);
assert(reasons[0] == "rating 4.5 +2");

cout << "TC04: PASS\n";

    // TC05: Low price only
assert(scoreProduct(p5, pref, reasons) == 2);
assert(reasons.size() == 1);
assert(reasons[0] == "low price +2");

cout << "TC05: PASS\n";

    // TC06: No matching rules
assert(scoreProduct(p6, pref, reasons) == 0);
assert(reasons.empty());
cout << "TC06: PASS\n";

    // TC07: Exactly 80% of budget
assert(scoreProduct(p7, pref, reasons) == 2);
assert(reasons.size() == 1);
assert(reasons[0] == "low price +2");

cout << "TC07: PASS\n";

    // TC08: Exactly equal to budget
evaluateCatalogue({p8}, pref,
                    recommendations, excluded);

assert(recommendations.size() == 1);
assert(excluded.empty());
assert(recommendations[0].score == 8);
cout << "TC08: PASS\n";

    // TC09: Above budget
evaluateCatalogue({p9}, pref,
                    recommendations, excluded);

assert(recommendations.empty());
assert(excluded.size() == 1);
cout << "TC09: PASS\n";

    // TC10: Empty category and brand
Preference emptyPref = pref;
emptyPref.category = "";
emptyPref.brand = "";

assert(scoreProduct(p1, emptyPref, reasons) == 4);
assert(reasons.size() == 2);
assert(reasons[0] == "rating 4.6 +2");
assert(reasons[1] == "low price +2");

cout << "TC10: PASS\n";

    // TC11: Empty catalogue
    evaluateCatalogue({}, pref,
                      recommendations, excluded);

    assert(recommendations.empty());
    assert(excluded.empty());
    cout << "TC11: PASS\n";

    // TC12: Multiple products
    evaluateCatalogue({p1, p2, p9}, pref,
                      recommendations, excluded);

    assert(recommendations.size() == 2);
    assert(excluded.size() == 1);

    assert(recommendations[0].product.id == "P001");
    assert(recommendations[0].score == 10);

    assert(recommendations[1].product.id == "P002");
    assert(recommendations[1].score == 3);

    assert(excluded[0].id == "P009");

    cout << "TC12: PASS\n";

    cout << "\nAll 12 T08 test cases passed!\n";

    return 0;
}