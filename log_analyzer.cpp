#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <map>
#include <vector>
#include <iomanip>

using namespace std;

struct LogStats {
    int totalRequests = 0;
    int status200 = 0;
    int status404 = 0;
    int status500 = 0;
    map<string, int> ipCounts;
    map<string, int> failedLogins;
};

// Demo ke liye realistic server log file generate karna
void generateSampleLogs(const string& filename) {
    ofstream out(filename);
    vector<string> sampleLogs = {
        "192.168.1.10 GET /index.html 200",
        "192.168.1.12 POST /login 401",
        "192.168.1.12 POST /login 401",
        "192.168.1.12 POST /login 401",
        "192.168.1.12 POST /login 401",
        "10.0.0.5 GET /dashboard 200",
        "172.16.0.8 GET /old-page 404",
        "192.168.1.10 GET /api/data 500",
        "10.0.0.5 GET /profile 200",
        "172.16.0.8 GET /missing.png 404",
        "192.168.1.15 GET /index.html 200",
        "192.168.1.10 GET /api/pay 500"
    };
    for (const auto& line : sampleLogs) {
        out << line << "\n";
    }
    out.close();
}

void drawBar(int count, int total) {
    int width = (total > 0) ? (count * 25) / total : 0;
    for (int i = 0; i < width; ++i) cout << "#";
    for (int i = width; i < 25; ++i) cout << ".";
}

int main() {
    string logFile = "server_access.log";
    generateSampleLogs(logFile);

    ifstream file(logFile);
    if (!file.is_open()) {
        cerr << "Error: Could not open log file!\n";
        return 1;
    }

    LogStats stats;
    string line, ip, method, endpoint;
    int status;

    while (getline(file, line)) {
        stringstream ss(line);
        if (ss >> ip >> method >> endpoint >> status) {
            stats.totalRequests++;
            stats.ipCounts[ip]++;

            if (status == 200) stats.status200++;
            else if (status == 404) stats.status404++;
            else if (status == 500) stats.status500++;
            else if (status == 401) stats.failedLogins[ip]++;
        }
    }
    file.close();

    // Visual Dashboard Output
    cout << "\n==========================================================\n";
    cout << "   C++ HIGH-SPEED SERVER LOG & SECURITY ANALYZER\n";
    cout << "==========================================================\n";
    cout << " Total Requests Parsed : " << stats.totalRequests << "\n";
    cout << "----------------------------------------------------------\n";
    cout << " HTTP STATUS BREAKDOWN:\n\n";

    cout << " [200 OK]       "; drawBar(stats.status200, stats.totalRequests);
    cout << "  " << setw(3) << stats.status200 << " reqs\n";

    cout << " [404 NotFound] "; drawBar(stats.status404, stats.totalRequests);
    cout << "  " << setw(3) << stats.status404 << " reqs\n";

    cout << " [500 ServerErr]"; drawBar(stats.status500, stats.totalRequests);
    cout << "  " << setw(3) << stats.status500 << " reqs\n";

    cout << "\n----------------------------------------------------------\n";
    cout << " SECURITY ALERTS (Brute-Force Detection):\n";
    bool threatFound = false;
    for (const auto& pair : stats.failedLogins) {
        if (pair.second >= 3) {
            cout << " [!] ALERT: IP " << left << setw(15) << pair.first 
                 << " had " << pair.second << " failed login attempts!\n";
            threatFound = true;
        }
    }
    if (!threatFound) cout << " [OK] No suspicious activity detected.\n";

    cout << "==========================================================\n\n";
    return 0;
}