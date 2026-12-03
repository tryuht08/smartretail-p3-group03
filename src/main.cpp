#include <fstream>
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
    string category, brand;
    long long budget;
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

// Temporary entry point to exercise T02 only; replaced when the team
// integrates the full pipeline.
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
int main(int argc, char* argv[]) {
    if (argc < 2) {
        cerr << "Usage: p3 <data_folder> [session_id] [K]\n";
        return 1;
    }
    string folder = argv[1];
    vector<Product> products;
    if (!loadProducts(folder + "/products.csv", products)) return 1;

    cout << "Loaded " << products.size() << " products\n";
    for (size_t i = 0; i < products.size(); i++) {
        cout << products[i].id << " " << products[i].name << " | "
             << products[i].category << " | " << products[i].brand << " | "
             << products[i].price << " | " << products[i].ratingTenths / 10
             << "." << products[i].ratingTenths % 10 << "\n";
    }
    if (argc >= 3) {
        int idx = findProduct(products, argv[2]);
        cout << "find " << argv[2] << " -> " << idx << "\n";
    }
    vector<Session> sessions;
    vector<Event> events;
    if (loadEvents(folder + "/customer_events.csv", products, sessions, events)) {
        cout << "Loaded " << sessions.size() << " sessions, "
             << events.size() << " events\n";
    }
    return 0;
}
