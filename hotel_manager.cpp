#include "hotel_manager.h"
#include <iostream>
#include <limits>

using namespace std;

// Step 1: Add a new hotel to the hotel list
void addHotel(vector<Hotel>& hotels) {
    Hotel h;
    h.id = hotels.size() + 1;  // Assign unique ID based on current size

    cin.ignore();  // Clear input buffer for getline()

    // Step 1.1: Collect hotel details from user
    cout << "Enter hotel name: ";
    getline(cin, h.name);

    cout << "Enter price (RM): ";
    cin >> h.price;

    cout << "Enter rating (0.0/5.0): ";
    cin >> h.rating;

    cout << "Enter distance from city centre (km): ";
    cin >> h.distance;

    //Store the new hotel in the list
    hotels.push_back(h);

    //Confirm addition
    cout << "Hotel added with ID: " << h.id << endl;
}

// Step 2: Display all hotels in the list
void viewHotels(const vector<Hotel>& hotels) {
    if (hotels.empty()) {
        cout << "No hotels available.\n";
        return;
    }

    //Print each hotel's details
    for (const auto& h : hotels) {
        cout << "ID: " << h.id
             << ", Name: " << h.name
             << ", Price: RM " << h.price
             << ", Rating: " << h.rating
             << ", Distance: " << h.distance << " km" << endl;
    }
}

