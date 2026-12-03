#include <iostream>
#include <string>
#include <limits>
#include <vector>
#include <iomanip>

using namespace std;
// Temporary structs for T05 testing only
struct Session {
    string session_id;
};

struct IdentityLink {
    string session_id;
    string customer_id;
};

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
    const vector<IdentityLink>& links) {

    // Count total and linked sessions
    int totalSessions = sessions.size();
    int linkedSessions = links.size();

    // Print identity matching information
    cout << "IDENTITY MATCHING\n";
    cout << "-------------------------\n";

    cout << "Total sessions: "
         << totalSessions << endl;

    cout << "Linked sessions: "
         << linkedSessions << endl;

    // Print each identity link
    for (int i = 0; i < linkedSessions; i++) {
        cout << links[i].session_id
             << " -> "
             << links[i].customer_id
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

// T05 - main
int main(int argc, char* argv[]) {
    string dataFolder;
    string sessionId;
    int K;

    // Test parseArgs()
    if (!parseArgs(argc, argv, dataFolder, sessionId, K)) {
        return 1;
    }

    cout << "Data folder: " << dataFolder << endl;
    cout << "Session ID: " << sessionId << endl;
    cout << "K: " << K << endl;

    cout << endl;

    // Sample sessions for testing
    vector<Session> sessions = {
        {"S001"},
        {"S002"},
        {"S003"},
        {"S004"},
        {"S005"}
    };

    // Sample identity links for testing
    vector<IdentityLink> links = {
        {"S001", "C001"},
        {"S002", "C002"},
        {"S003", "C003"}
    };

    // Test 1: Normal identity matching
    printIdentitySummary(sessions, links);

    // Test 2: Zero sessions
    cout << endl;
    sessions.clear();
    links.clear();

    printIdentitySummary(sessions, links);

    return 0;
}