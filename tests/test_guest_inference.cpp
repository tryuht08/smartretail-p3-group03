// T12 isolated check for TC06: GUEST purchases must not drive preferences.
// Uses the team's real data/full CSVs. Does not modify input files.
// Rename the original entry point only inside this test translation unit.
#define main smartretail_project_main
#include "../src/main.cpp"
#undef main

int main() {
    vector<Product> products;
    vector<Transaction> transactions;
    if (!loadProducts("data/full/products.csv", products) ||
        !loadTransactions("data/full/transactions.csv", products, transactions)) {
        cerr << "FAIL: cannot load full products and transactions\n";
        return 1;
    }
    // The file includes real GUEST transactions; the test attaches a GUEST
    // identity to an isolated in-memory session to exercise T07's rule.
    bool hasGuestPurchase = false;
    for (size_t i = 0; i < transactions.size(); i++) {
        if (transactions[i].customerId == "GUEST") {
            hasGuestPurchase = true;
            break;
        }
    }
    if (!hasGuestPurchase) {
        cerr << "FAIL: data/full has no GUEST transactions to test\n";
        return 1;
    }
    Session s;
    s.id = "T12-GUEST-FIXTURE";
    Link link;
    link.sessionId = s.id;
    link.customerId = "GUEST";
    vector<Link> links(1, link);

    // Without VIEW events, GUEST purchases must NOT select branch (a).
    Preference noView = inferPreference(s, products, links, transactions);
    if (noView.branch != 'c' || !noView.sourceIds.empty()) {
        cerr << "FAIL: GUEST purchases incorrectly affected branch (c)\n";
        return 1;
    }

    // With a real catalogue product viewed, GUEST must use branch (b).
    s.viewedIds.push_back("P001");
    Preference withView = inferPreference(s, products, links, transactions);
    if (withView.branch != 'b' || withView.category != "Running Shoes" ||
        withView.brand != "Nike" || withView.budget != 3590000 ||
        withView.sourceIds.size() != 1 || withView.sourceIds[0] != "P001") {
        cerr << "FAIL: GUEST purchases incorrectly affected branch (b)\n";
        return 1;
    }
    cout << "PASS: GUEST transactions ignored in branches (b) and (c)\n";
    return 0;
}
