#include "file_io.h"
#include <fstream>
#include <iostream>
#include <sstream>
#include <sys/stat.h>

using namespace std;

// Check if a file exists on the file system
bool fileExists(const string& filename) {
    struct stat buffer;
    return (stat(filename.c_str(), &buffer) == 0);
}

// Save hotel and graph data to a text file in a custom format
bool saveDataAsText(const vector<Hotel>& hotels,
                   const map<string, Destination>& graph,
                   const string& filename) {
    ofstream outFile(filename);
    if (!outFile) {
        cerr << "Error: Cannot open file for writing: " << filename << endl;
        return false;
    }

    try {
        // Step 1: Write metadata header and format guide
        outFile << "# Travel Planner Data v1.0\n";
        outFile << "# Format: ID|Name|Price|Rating|Distance\n";

        // Step 2: Write hotel data section
        outFile << "[HOTELS]\n";
        outFile << hotels.size() << "\n";
        for (const auto& hotel : hotels) {
            outFile << hotel.id << "|"
                    << hotel.name << "|"
                    << hotel.price << "|"
                    << hotel.rating << "|"
                    << hotel.distance << "\n";
        }

        // Step 3: Write graph data section
        outFile << "\n[GRAPH]\n";
        outFile << graph.size() << "\n";
        for (const auto& [name, dest] : graph) {
            outFile << name << "|" << dest.neighbors.size();
            for (const auto& [neighbor, distance] : dest.neighbors) {
                outFile << "|" << neighbor << "|" << distance;
            }
            outFile << "\n";
        }

        // Step 4: Finalize
        outFile.close();
        cout << "Data successfully saved to " << filename << endl;
        return true;
    } catch (...) {
        cerr << "Error occurred while saving data!" << endl;
        outFile.close();
        return false;
    }
}

// Load hotel and graph data from a text file
bool loadDataFromText(vector<Hotel>& hotels,
                     map<string, Destination>& graph,
                     const string& filename) {
    // Step 1: Check file existence
    if (!fileExists(filename)) {
        cerr << "Error: File not found: " << filename << endl;
        return false;
    }

    ifstream inFile(filename);
    if (!inFile) {
        cerr << "Error: Cannot open file for reading: " << filename << endl;
        return false;
    }

    try {
        hotels.clear();
        graph.clear();

        string line;

        // Step 2: Skip headers and locate [HOTELS] section
        while (getline(inFile, line)) {
            if (line.empty() || line[0] == '#') continue;
            if (line == "[HOTELS]") break;
        }

        // Step 3: Read hotel data count and parse each hotel entry
        size_t hotelCount;
        inFile >> hotelCount;
        inFile.ignore(); // Skip newline after reading hotelCount

        for (size_t i = 0; i < hotelCount; ++i) {
            getline(inFile, line);
            istringstream iss(line);
            string token;
            Hotel hotel;

            getline(iss, token, '|');
            hotel.id = stoi(token);

            getline(iss, hotel.name, '|');

            getline(iss, token, '|');
            hotel.price = stod(token);

            getline(iss, token, '|');
            hotel.rating = stod(token);

            getline(iss, token);
            hotel.distance = stod(token);

            hotels.push_back(hotel);
        }

        // Step 4: Locate [GRAPH] section
        while (getline(inFile, line)) {
            if (line.empty()) continue;
            if (line == "[GRAPH]") break;
        }

        // Step 5: Read graph size and parse each destination's neighbors
        size_t graphSize;
        inFile >> graphSize;
        inFile.ignore(); // Skip newline

        for (size_t i = 0; i < graphSize; ++i) {
            getline(inFile, line);
            istringstream iss(line);
            string token;
            string name;
            size_t neighborCount;

            getline(iss, name, '|');
            getline(iss, token, '|');
            neighborCount = stoul(token);

            Destination dest;
            dest.name = name;

            for (size_t j = 0; j < neighborCount; ++j) {
                string neighbor;
                double distance;

                getline(iss, neighbor, '|');
                getline(iss, token, '|');
                distance = stod(token);

                dest.neighbors[neighbor] = distance;
            }

            graph[name] = dest;
        }

        // Step 6: Finalize
        inFile.close();
        cout << "Data successfully loaded from " << filename << endl;
        return true;
    } catch (...) {
        cerr << "Error occurred while loading data!" << endl;
        inFile.close();
        return false;
    }
}
