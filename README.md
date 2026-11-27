# High-Speed C++ Server Log & Security Analyzer

A lightweight, high-performance C++ CLI tool built to parse web server access logs, track HTTP status distributions (200, 404, 500), and detect potential brute-force login attacks in real time.

## Key Features
- **High-Speed File Parsing:** Processes server log lines using C++ file streams (`fstream` and `stringstream`).
- **Visual Traffic Breakdown:** Renders an instant ASCII bar chart of HTTP status codes directly in the console.
- **Brute-Force Threat Detection:** Flags suspicious IP addresses with repeated failed login attempts (401 Unauthorized).

## How to Compile and Run
Compile with `g++ -O3 log_analyzer.cpp -o log_analyzer` and run `./log_analyzer` in your terminal.
