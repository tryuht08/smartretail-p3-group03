#include <fstream>
#include <iomanip>
#include <limits>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

struct Product {
    string id, name, category, brand;
    long long price;
    int ratingTenths;
};

struct Event {
    string sessionId, timestamp, type, productId;
};

struct Link {
    string sessionId, customerId, linkedAt, source;
};

struct Transaction {
    string id, customerId, productId;
    int quantity;
    long long totalAmount;
};

struct Preference {
    char branch;
    string category, brand;
    long long budget;
    vector<string> sourceIds;
};

struct Recommendation {
    Product product;
    int score;
    vector<string> reasons;
};

struct Session {
    string id;
    vector<string> viewedIds;
};

string trim(const string& s) {
    int first = 0;
    int last = static_cast<int>(s.size()) - 1;
    while (first <= last && (s[first] == ' ' || s[first] == '\t' ||
                             s[first] == '\r' || s[first] == '\n')) {
        first++;
    }
    while (last >= first && (s[last] == ' ' || s[last] == '\t' ||
                             s[last] == '\r' || s[last] == '\n')) {
        last--;
    }
    return s.substr(first, last - first + 1);
}

void splitCsv(const string& line, vector<string>& fields) {
    fields.clear();
    string current = "";
    for (size_t i = 0; i < line.size(); i++) {
        if (line[i] == ',') {
            fields.push_back(trim(current));
            current = "";
        } else {
            current += line[i];
        }
    }
    fields.push_back(trim(current));
}

bool isAllDigits(const string& s) {
    if (s.empty()) return false;
    for (size_t i = 0; i < s.size(); i++) {
        if (s[i] < '0' || s[i] > '9') return false;
    }
    return true;
}

bool parsePrice(const string& s, long long& price) {
    if (!isAllDigits(s) || s.size() > 15) return false;
    long long value = 0;
    for (size_t i = 0; i < s.size(); i++) {
        value = value * 10 + (s[i] - '0');
    }
    if (value <= 0) return false;
    price = value;
    return true;
}

bool parseRating(const string& s, int& tenths) {
    int value;
    if (s.size() == 1 && isAllDigits(s)) {                       // "4"
        value = (s[0] - '0') * 10;
    } else if (s.size() == 3 && s[1] == '.' &&
               isAllDigits(s.substr(0, 1)) && isAllDigits(s.substr(2, 1))) {  // "4.6"
        value = (s[0] - '0') * 10 + (s[2] - '0');
    } else {
        return false;
    }
    if (value > 50) return false;
    tenths = value;
    return true;
}

int findProductLinear(const vector<Product>& products, const string& id) {
    for (size_t i = 0; i < products.size(); i++) {
        if (products[i].id == id) return static_cast<int>(i);
    }
    return -1;
}

void warnLine(const string& path, int lineNo, const string& reason) {
    cerr << "WARNING: " << path << " line " << lineNo << ": " << reason
         << " -> skipped\n";
}

void sortProductsById(vector<Product>& products) {
    int n = static_cast<int>(products.size());
    for (int i = 0; i < n - 1; i++) {
        int smallest = i;
        for (int j = i + 1; j < n; j++) {
            if (products[j].id < products[smallest].id) smallest = j;
        }
        if (smallest != i) {
            Product temp = products[i];
            products[i] = products[smallest];
            products[smallest] = temp;
        }
    }
}

bool loadProducts(const string& path, vector<Product>& products) {
    products.clear();
    ifstream in(path.c_str());
    if (!in.is_open()) {
        cerr << "ERROR: cannot open file '" << path << "'\n";
        return false;
    }

    string line;
    int lineNo = 0;
    vector<string> f;
    while (getline(in, line)) {
        lineNo++;
        if (lineNo == 1) continue;           // header
        if (trim(line).empty()) continue;    // blank line

        splitCsv(line, f);
        if (f.size() != 6) {
            warnLine(path, lineNo, "expected 6 fields");
            continue;
        }
        if (f[0].empty() || f[1].empty() || f[2].empty() || f[3].empty()) {
            warnLine(path, lineNo, "empty id/name/category/brand");
            continue;
        }
        long long price;
        if (!parsePrice(f[4], price)) {
            warnLine(path, lineNo, "invalid price '" + f[4] + "'");
            continue;
        }
        int ratingTenths;
        if (!parseRating(f[5], ratingTenths)) {
            warnLine(path, lineNo, "invalid rating '" + f[5] + "'");
            continue;
        }
        if (findProductLinear(products, f[0]) != -1) {
            warnLine(path, lineNo, "duplicate product_id '" + f[0] + "'");
            continue;
        }

        Product p;
        p.id = f[0];
        p.name = f[1];
        p.category = f[2];
        p.brand = f[3];
        p.price = price;
        p.ratingTenths = ratingTenths;
        products.push_back(p);
    }

    sortProductsById(products);
    return true;
}

int findProductBinary(const vector<Product>& products, const string& id,
                      int low, int high) {
    if (low > high) return -1;                       // base case: empty range
    int mid = low + (high - low) / 2;
    if (products[mid].id == id) return mid;          // base case: found
    if (id < products[mid].id) {
        return findProductBinary(products, id, low, mid - 1);
    }
    return findProductBinary(products, id, mid + 1, high);
}

// Convenience wrapper so callers do not repeat the 0 / size-1 bounds.
int findProduct(const vector<Product>& products, const string& id) {
    return findProductBinary(products, id, 0,
                             static_cast<int>(products.size()) - 1);
}

// ================== T03: LOAD EVENTS & SESSIONS ==================

int findOrCreateSession(vector<Session>& sessions, const string& id) {
    for (int i = 0; i < (int)sessions.size(); i++) {
        if (sessions[i].id == id) {
            return i;
        }
    }
    Session s;
    s.id = id;
    sessions.push_back(s);
    return (int)sessions.size() - 1;
}

bool validTime(const string& time) {
    return !trim(time).empty();
}

bool loadEvents(const string& filename,
                const vector<Product>& products,
                vector<Session>& sessions,
                vector<Event>& events) {
    sessions.clear();
    events.clear();
    ifstream file(filename.c_str());
    if (!file.is_open()) {
        cerr << "ERROR: cannot open file '" << filename << "'\n";
        return false;
    }

    string line;
    getline(file, line); // skip header
    int lineNumber = 1;
    vector<string> fields;

    while (getline(file, line)) {
        lineNumber++;
        if (trim(line).empty()) continue;

        splitCsv(line, fields);
        if (fields.size() != 4) {
            warnLine(filename, lineNumber, "expected 4 fields");
            continue;
        }

        Event e;
        e.sessionId = fields[0];
        e.timestamp = fields[1];
        e.type = fields[2];
        e.productId = fields[3];

        if (e.sessionId.empty() || e.type.empty() ||
            e.productId.empty() || !validTime(e.timestamp)) {
            warnLine(filename, lineNumber, "empty field or invalid timestamp");
            continue;
        }

        if (e.type == "VIEW" && findProduct(products, e.productId) == -1) {
            warnLine(filename, lineNumber, "unknown product_id '" + e.productId + "'");
            continue;
        }

        int pos = findOrCreateSession(sessions, e.sessionId);
        events.push_back(e);
        if (e.type == "VIEW") {
            sessions[pos].viewedIds.push_back(e.productId);
        }
    }
    return true;
}
// ================== T04: LOAD IDENTITY LINKS & TRANSACTIONS ==================

bool parsePositiveInt(const string& s, int& outValue) {
    if (!isAllDigits(s) || s.size() > 9) return false;
    long long val = 0;
    for (size_t i = 0; i < s.size(); i++) {
        val = val * 10 + (s[i] - '0');
    }
    if (val <= 0) return false;
    outValue = static_cast<int>(val);
    return true;
}

bool parseNonNegativeAmount(const string& s, long long& outValue) {
    if (!isAllDigits(s) || s.size() > 15) return false;
    long long val = 0;
    for (size_t i = 0; i < s.size(); i++) {
        val = val * 10 + (s[i] - '0');
    }
    outValue = val;
    return true;
}

bool sessionExists(const vector<Session>& sessions, const string& sessionId) {
    for (size_t i = 0; i < sessions.size(); i++) {
        if (sessions[i].id == sessionId) return true;
    }
    return false;
}

int findLink(const vector<Link>& links, const string& sessionId) {
    for (size_t i = 0; i < links.size(); i++) {
        if (links[i].sessionId == sessionId) return static_cast<int>(i);
    }
    return -1;
}

bool loadIdentityLinks(const string& path,
                       const vector<Session>& sessions,
                       vector<Link>& links) {
    links.clear();
    ifstream in(path.c_str());
    if (!in.is_open()) {
        cerr << "ERROR: cannot open file '" << path << "'\n";
        return false;
    }

    string line;
    int lineNo = 0;
    vector<string> f;
    while (getline(in, line)) {
        lineNo++;
        if (lineNo == 1) continue;
        if (trim(line).empty()) continue;

        splitCsv(line, f);
        if (f.size() != 4 || f[0].empty() || f[1].empty()) {
            warnLine(path, lineNo, "expected 4 fields with non-empty session_id and customer_id");
            continue;
        }
        if (!sessionExists(sessions, f[0])) {
            warnLine(path, lineNo, "session '" + f[0] + "' not found in events");
            continue;
        }
        if (findLink(links, f[0]) != -1) {
            warnLine(path, lineNo, "duplicate link for '" + f[0] + "' (keeping first)");
            continue;
        }

        Link item;
        item.sessionId = f[0];
        item.customerId = f[1];
        item.linkedAt = f[2];
        item.source = f[3];
        links.push_back(item);
    }
    return true;
}

bool loadTransactions(const string& path,
                      const vector<Product>& products,
                      vector<Transaction>& transactions) {
    transactions.clear();
    ifstream in(path.c_str());
    if (!in.is_open()) {
        cerr << "ERROR: cannot open file '" << path << "'\n";
        return false;
    }

    string line;
    int lineNo = 0;
    vector<string> f;
    while (getline(in, line)) {
        lineNo++;
        if (lineNo == 1) continue;
        if (trim(line).empty()) continue;

        splitCsv(line, f);
        if (f.size() != 5 || f[0].empty() || f[1].empty() || f[2].empty()) {
            warnLine(path, lineNo, "expected 5 fields with non-empty IDs");
            continue;
        }

        int qty = 0;
        long long totalAmount = 0;
        if (!parsePositiveInt(f[3], qty) || !parseNonNegativeAmount(f[4], totalAmount)) {
            warnLine(path, lineNo, "invalid quantity or total_amount");
            continue;
        }
        if (findProduct(products, f[2]) == -1) {
            warnLine(path, lineNo, "unknown product_id '" + f[2] + "'");
            continue;
        }

        Transaction tx;
        tx.id = f[0];
        tx.customerId = f[1];
        tx.productId = f[2];
        tx.quantity = qty;
        tx.totalAmount = totalAmount;
        transactions.push_back(tx);
    }
    return true;
}

// T05 - Parse command-line arguments
bool parseArgs(int argc, char* argv[],
               string& dataFolder,
               string& sessionId,
               int& K) {

    // Check the number of arguments
    if (argc < 2 || argc > 4) {
        cerr << "Usage: p3 <data_folder> [session_id] [K]\n";
        return false;
    }

    // Assign default values
    dataFolder = argv[1];
    sessionId = "";
    K = 3;

    // Read the optional session ID
    if (argc >= 3) {
        sessionId = argv[2];
    }

    // Read and validate K
    if (argc == 4) {
        string input = argv[3];
        int value = 0;

        if (input.empty()) {
            cerr << "Error: Invalid K.\n";
            return false;
        }

        for (char c : input) {
            if (c < '0' || c > '9') {
                cerr << "Error: K must be a positive integer.\n";
                return false;
            }

            int digit = c - '0';

            if (value > (numeric_limits<int>::max() - digit) / 10) {
                cerr << "Error: K is too large.\n";
                return false;
            }

            value = value * 10 + digit;
        }

        if (value <= 0) {
            cerr << "Error: K must be greater than 0.\n";
            return false;
        }

        K = value;
    }

    return true;
}

// T05 - Print identity matching summary
void printIdentitySummary(
    const vector<Session>& sessions,
    const vector<Link>& links) {

    // Count total and linked sessions
    int totalSessions = static_cast<int>(sessions.size());
    int linkedSessions = static_cast<int>(links.size());

    // Print identity matching information
    cout << "IDENTITY MATCHING\n";
    cout << "-------------------------\n";

    cout << "Total sessions: "
         << totalSessions << endl;

    cout << "Linked sessions: "
         << linkedSessions << endl;

    // Print each identity link
    for (int i = 0; i < linkedSessions; i++) {
        cout << links[i].sessionId
             << " -> "
             << links[i].customerId
             << endl;
    }

    // Calculate identity match rate
    double matchRate;

    if (totalSessions == 0) {
        matchRate = 0.0;
    } else {
        matchRate =
            100.0 * linkedSessions / totalSessions;
    }

    // Print match rate with 2 decimal places
    cout << fixed << setprecision(2);

    cout << "Identity match rate: "
         << matchRate << "%" << endl;
}

// T08: Score a product
int scoreProduct(const Product& p,
                 const Preference& pref,
                 vector<string>& reasons) {

    int score = 0;
    reasons.clear();

    if (!pref.category.empty() && p.category == pref.category) {
        score += 3;
        reasons.push_back("same category +3");
    }

    if (!pref.brand.empty() && p.brand == pref.brand) {
        score += 3;
        reasons.push_back("same brand +3");
    }

    if (p.ratingTenths >= 45) {
        score += 2;
        reasons.push_back(
            "rating " +
            to_string(p.ratingTenths / 10) + "." +
            to_string(p.ratingTenths % 10) + " +2"
    );
    }

    if (p.price * 10 <= pref.budget * 8) {
        score += 2;
        reasons.push_back("low price +2");
    }

    return score;
}

// T08: Filter and evaluate the catalogue
void evaluateCatalogue(
    const vector<Product>& products,
    const Preference& pref,
    vector<Recommendation>& recommendations,
    vector<Product>& excluded) {

    recommendations.clear();
    excluded.clear();

    for (size_t i = 0; i < products.size(); i++) {

        if (products[i].price > pref.budget) {
            excluded.push_back(products[i]);
        }
        else {
            Recommendation rec;

            rec.product = products[i];

            rec.score = scoreProduct(
                rec.product, pref, rec.reasons
            );

            recommendations.push_back(rec);
        }
    }
    }
// ================== T07: PREFERENCE INFERENCE [CORE] ==================

string mostFrequentValue(const vector<string>& values) {
    vector<string> keys;
    vector<int> counts;
    string bestVal = "";
    int bestCount = 0;

    for (size_t i = 0; i < values.size(); i++) {
        int found = -1;
        for (size_t k = 0; k < keys.size(); k++) {
            if (keys[k] == values[i]) {
                found = static_cast<int>(k);
                break;
            }
        }
        if (found == -1) {
            keys.push_back(values[i]);
            counts.push_back(1);
            found = static_cast<int>(keys.size()) - 1;
        } else {
            counts[found]++;
        }
        if (counts[found] > bestCount) {
            bestCount = counts[found];
            bestVal = keys[found];
        }
    }
    return bestVal;
}

Preference inferPreference(const Session& session,
                           const vector<Product>& products,
                           const vector<Link>& links,
                           const vector<Transaction>& transactions) {
    Preference pref;
    pref.branch = 'c';
    pref.category = "";
    pref.brand = "";
    pref.budget = 0;

    // Branch (a): Identified session with valid purchase history (non-GUEST)
    int linkIdx = findLink(links, session.id);
    if (linkIdx != -1 && links[linkIdx].customerId != "GUEST") {
        const string& custId = links[linkIdx].customerId;
        vector<string> cats, brands;
        long long maxUnitPrice = 0;

        for (size_t i = 0; i < transactions.size(); i++) {
            if (transactions[i].customerId != custId) continue;
            int pIdx = findProduct(products, transactions[i].productId);
            if (pIdx == -1) continue;

            cats.push_back(products[pIdx].category);
            brands.push_back(products[pIdx].brand);
            pref.sourceIds.push_back(products[pIdx].id);

            long long unitPrice = (transactions[i].quantity > 0)
                ? (transactions[i].totalAmount / transactions[i].quantity)
                : products[pIdx].price;
            if (unitPrice > maxUnitPrice) maxUnitPrice = unitPrice;
        }

        if (!pref.sourceIds.empty()) {
            pref.branch = 'a';
            pref.category = mostFrequentValue(cats);
            pref.brand = mostFrequentValue(brands);
            pref.budget = maxUnitPrice * 120 / 100;
            return pref;
        }
    }

    // Branch (b): Anonymous or no purchases, but has VIEW events
    if (!session.viewedIds.empty()) {
        vector<string> cats, brands;
        long long maxViewedPrice = 0;

        for (size_t i = 0; i < session.viewedIds.size(); i++) {
            int pIdx = findProduct(products, session.viewedIds[i]);
            if (pIdx == -1) continue;

            cats.push_back(products[pIdx].category);
            brands.push_back(products[pIdx].brand);
            pref.sourceIds.push_back(products[pIdx].id);
            if (products[pIdx].price > maxViewedPrice) {
                maxViewedPrice = products[pIdx].price;
            }
        }

        if (!pref.sourceIds.empty()) {
            pref.branch = 'b';
            pref.category = mostFrequentValue(cats);
            pref.brand = mostFrequentValue(brands);
            pref.budget = maxViewedPrice;
            return pref;
        }
    }

    // Branch (c): Fallback - no purchases and no VIEW events
    long long maxCatalogPrice = 0;
    for (size_t i = 0; i < products.size(); i++) {
        if (products[i].price > maxCatalogPrice) {
            maxCatalogPrice = products[i].price;
        }
    }
    pref.branch = 'c';
    pref.budget = maxCatalogPrice;
    return pref;
}


bool comesBefore(const Recommendation& a, const Recommendation& b) {
    if (a.score != b.score)
        return a.score > b.score;

    if (a.product.ratingTenths != b.product.ratingTenths)
        return a.product.ratingTenths > b.product.ratingTenths;

    if (a.product.price != b.product.price)
        return a.product.price < b.product.price;

    return a.product.id < b.product.id;
}

void sortRecommendations(vector<Recommendation>& recommendations) {
    int n = (int)recommendations.size();

    for (int i = 0; i < n - 1; i++) {
        bool swapped = false;

        for (int j = 0; j < n - i - 1; j++) {
            if (comesBefore(recommendations[j + 1], recommendations[j])) {
                Recommendation temp = recommendations[j];
                recommendations[j] = recommendations[j + 1];
                recommendations[j + 1] = temp;
                swapped = true;
            }
        }

        if (!swapped) break;
    }
}

vector<Recommendation> topK(
    const vector<Recommendation>& recommendations, int k = 3) {

    vector<Recommendation> result;

    if (k <= 0) return result;

    vector<Recommendation> sorted = recommendations;
    sortRecommendations(sorted);

    int count = k;
    if (count > (int)sorted.size())
        count = (int)sorted.size();

    for (int i = 0; i < count; i++) {
        result.push_back(sorted[i]);
    }

    return result;
}

// ================== T10: FORMAT CURRENCY & PRINT SESSION REPORT ==================

// 2280000 -> "2,280,000". Prices and budgets are always positive (VND).
string formatCurrency(long long amount) {
    if (amount == 0) return "0";

    string digits = "";
    while (amount > 0) {
        digits = char('0' + amount % 10) + digits;
        amount = amount / 10;
    }

    string result = "";
    int count = 0;
    for (int i = static_cast<int>(digits.size()) - 1; i >= 0; i--) {
        if (count > 0 && count % 3 == 0) result = "," + result;
        result = digits[i] + result;
        count++;
    }
    return result;
}

// "P005" -> "P005 Nike Revolution 7" (just the id if it is not in the catalogue).
string productLabel(const vector<Product>& products, const string& id) {
    int pos = findProduct(products, id);
    if (pos == -1) return id;
    return products[pos].id + " " + products[pos].name;
}

// ["P002", "P006"] -> "P002 Adidas Ultraboost 5, P006 Adidas Duramo SL"
string joinLabels(const vector<string>& ids, const vector<Product>& products) {
    string text = "";
    for (size_t i = 0; i < ids.size(); i++) {
        if (i > 0) text += ", ";
        text += productLabel(products, ids[i]);
    }
    return text;
}

// ["same category +3", "same brand +3"] -> "same category +3, same brand +3"
string joinReasons(const vector<string>& reasons) {
    string text = "";
    for (size_t i = 0; i < reasons.size(); i++) {
        if (i > 0) text += ", ";
        text += reasons[i];
    }
    return text;
}

// Excluded products -> " (P001, P002)" or "" when nothing was excluded.
string joinIds(const vector<Product>& items) {
    if (items.empty()) return "";
    string text = " (";
    for (size_t i = 0; i < items.size(); i++) {
        if (i > 0) text += ", ";
        text += items[i].id;
    }
    return text + ")";
}

// Print the full report of one session.
// customerId is "" for an anonymous session; branch is 'a', 'b' or 'c';
// sourceIds are the product ids used for the inference (purchased or viewed).
void printSessionReport(const string& sessionId,
                        const string& customerId,
                        char branch,
                        const vector<string>& sourceIds,
                        const Preference& pref,
                        const vector<Recommendation>& top,
                        const vector<Product>& excluded,
                        const vector<Product>& products,
                        int K) {
    string title;
    string listName;
    if (branch == 'a') {
        title = "IDENTIFIED " + customerId + " -> preference from purchase history";
        listName = "Purchased: ";
    } else if (branch == 'b') {
        title = (customerId.empty() || customerId == "GUEST" ? string("ANONYMOUS")
                                    : "IDENTIFIED " + customerId + " (no purchases)")
                + " -> fallback to session views";
        listName = "Viewed: ";
    } else {
        title = "no purchase or view data -> recommend by rating";
        listName = "Used for inference: none";
    }

    cout << "SESSION " << sessionId << "        [BRANCH (" << branch << "): "
         << title << "]\n";
    cout << listName << joinLabels(sourceIds, products) << "\n";

    cout << "Inferred: category = " << (pref.category.empty() ? "(none)" : pref.category)
         << " | brand = " << (pref.brand.empty() ? "(none)" : pref.brand)
         << " | budget = " << formatCurrency(pref.budget) << "\n";
    cout << "TOP " << K << " RECOMMENDATIONS\n";

    for (size_t i = 0; i < top.size(); i++) {
        string label = top[i].product.id + " " + top[i].product.name;
        cout << i + 1 << ". " << left << setw(34) << label << right
             << setw(2) << top[i].score << "/10   "
             << joinReasons(top[i].reasons) << "\n";
    }

    cout << "Excluded (over budget): " << excluded.size() << " products"
         << joinIds(excluded) << "\n\n";
}

int main(int argc, char* argv[]) {
    string dataFolder, sessionId;
    int K = 3;
    if (!parseArgs(argc, argv, dataFolder, sessionId, K)) return 1;

    vector<Product> products;
    if (!loadProducts(dataFolder + "/products.csv", products)) return 1;

    vector<Session> sessions;
    vector<Event> events;
    if (!loadEvents(dataFolder + "/customer_events.csv", products, sessions, events)) return 1;

    vector<Link> links;
    if (!loadIdentityLinks(dataFolder + "/identity_links.csv", sessions, links)) return 1;

    vector<Transaction> transactions;
    if (!loadTransactions(dataFolder + "/transactions.csv", products, transactions)) return 1;

    cout << "Loaded: " << products.size() << " products, "
         << events.size() << " events (" << sessions.size() << " sessions), "
         << links.size() << " links, "
         << transactions.size() << " transactions\n\n";
    printIdentitySummary(sessions, links);

    cout << "\n";
    bool foundSession = false;
    for (size_t i = 0; i < sessions.size(); i++) {
        if (!sessionId.empty() && sessions[i].id != sessionId) continue;
        foundSession = true;

        string customerId = "";
        for (size_t j = 0; j < links.size(); j++) {
            if (links[j].sessionId == sessions[i].id) {
                customerId = links[j].customerId;
                break;
            }
        }

        Preference pref = inferPreference(sessions[i], products, links, transactions);
        vector<Recommendation> recommendations;
        vector<Product> excluded;
        evaluateCatalogue(products, pref, recommendations, excluded);
        vector<Recommendation> top = topK(recommendations, K);

        printSessionReport(sessions[i].id, customerId, pref.branch,
                           pref.sourceIds, pref, top, excluded, products, K);
    }

    if (!sessionId.empty() && !foundSession) {
        cout << "Session not found: " << sessionId << "\n";
    }
     return 0;
}
