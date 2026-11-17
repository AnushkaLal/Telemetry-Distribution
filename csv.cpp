#include "telemetry.hpp"
#include <fstream>
#include <sstream>
#include <stdexcept>
using namespace std;

vector<Telemetry> loadTelemetry(const string& filename) {
    ifstream file(filename);
    if (!file) throw runtime_error("Cannot open dataset: " + filename);
    vector<Telemetry> rows;
    string line;
    getline(file, line); // header
    while (getline(file, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string timestamp, satellite, sensor, value;
        if (!getline(ss, timestamp, ',') || !getline(ss, satellite, ',') ||
            !getline(ss, sensor, ',') || !getline(ss, value, ',')) continue;
        try { 
            rows.push_back({timestamp, satellite, sensor, stod(value)}); 
        } catch (...) { }
    }
    if (rows.empty()) throw runtime_error("Dataset contains no readable telemetry rows.");
    return rows;
}
