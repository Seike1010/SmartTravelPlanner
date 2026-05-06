#include "search_engine.h"
#include <algorithm>
#include <iostream>
#include <iomanip>

using namespace std;

// Step 1: Sort the hotels alphabetically by name using std::sort
void sortHotelsByName(vector<Hotel>& hotels) {
    sort(hotels.begin(), hotels.end(), [](const Hotel& a, const Hotel& b) {
        return a.name < b.name;
    });
}

// Step 2: Perform binary search on the sorted hotel list by name
int binarySearchByName(const vector<Hotel>& hotels, const string& target) {
    int left = 0;
    int right = hotels.size() - 1;

    while (left <= right) {
        int mid = left + (right - left) / 2;

        //Check for match
        if (hotels[mid].name == target) {
            return mid;
        }
        //Narrow down search to right half
        else if (hotels[mid].name < target) {
            left = mid + 1;
        }
        //Narrow down search to left half
        else {
            right = mid - 1;
        }
    }

    //Return -1 if not found
    return -1;
}

// Step 3: Display detailed information about a selected hotel
void displayHotelDetails(const Hotel& hotel) {
    cout << "\n=== Hotel Details ===\n";
    cout << left << setw(15) << "ID:" << hotel.id << endl;
    cout << setw(15) << "Name:" << hotel.name << endl;
    cout << setw(15) << "Price:" << fixed << setprecision(2) << hotel.price << endl;
    cout << setw(15) << "Rating:" << setprecision(1) << hotel.rating << "/5.0" << endl;
    cout << setw(15) << "Distance:" << setprecision(2) << hotel.distance << " km" << endl;
    cout << endl;
}
