#include "sort_controller.h"
#include <iostream>
#include <algorithm>
#include <iomanip>

using namespace std;

// Step 1: Display the sorted list of hotels in a formatted table
void displaySortedHotels(const vector<Hotel>& hotels, const string& sortCriteria) {
    if (hotels.empty()) {
        cout << "No hotels to display.\n";
        return;
    }

    cout << "\n=== Hotels Sorted by " << sortCriteria << " ===\n";
    cout << left << setw(5) << "ID"
         << setw(25) << "Name"
         << setw(10) << "Price"
         << setw(10) << "Rating"
         << setw(15) << "Distance" << endl;
    cout << string(65, '-') << endl;

    for (const auto& hotel : hotels) {
        cout << left << setw(5) << hotel.id
             << setw(25) << hotel.name
             << setw(10) << fixed << setprecision(2) << hotel.price
             << setw(10) << setprecision(1) << hotel.rating
             << setw(15) << setprecision(2) << hotel.distance << endl;
    }
    cout << endl;
}

// Step 2: Sort hotels by price (ascending) using Bubble Sort
void bubbleSortByPrice(vector<Hotel>& hotels, bool displayResults) {
    if (hotels.empty()) {
        cout << "No hotels to sort.\n";
        return;
    }

    bool swapped;
    for (size_t i = 0; i < hotels.size() - 1; ++i) {
        swapped = false;
        for (size_t j = 0; j < hotels.size() - i - 1; ++j) {
            if (hotels[j].price > hotels[j + 1].price) {
                swap(hotels[j], hotels[j + 1]);
                swapped = true;
            }
        }
        //If no swaps, the list is already sorted
        if (!swapped) break;
    }

    if (displayResults) {
        displaySortedHotels(hotels, "Price (Low to High)");
    }
}

// Step 3: Merge operation used in merge sort (by rating, descending)
void merge(vector<Hotel>& hotels, int left, int mid, int right) {
    vector<Hotel> temp(right - left + 1);
    int i = left, j = mid + 1, k = 0;

    while (i <= mid && j <= right) {
        //Keep highest-rated hotels first
        if (hotels[i].rating >= hotels[j].rating) {
            temp[k++] = hotels[i++];
        } else {
            temp[k++] = hotels[j++];
        }
    }

    // Copy remaining elements
    while (i <= mid) temp[k++] = hotels[i++];
    while (j <= right) temp[k++] = hotels[j++];

    // Copy back to original array
    for (int p = 0; p < k; ++p) {
        hotels[left + p] = temp[p];
    }
}

// Step 4: Merge Sort by rating in descending order
void mergeSortByRating(vector<Hotel>& hotels, int left, int right, bool displayResults) {
    if (hotels.empty()) {
        cout << "No hotels to sort.\n";
        return;
    }

    if (left < right) {
        int mid = left + (right - left) / 2;
        mergeSortByRating(hotels, left, mid, false);
        mergeSortByRating(hotels, mid + 1, right, false);
        merge(hotels, left, mid, right);
    }

    //Only display once after the top-level call
    if (displayResults && left == 0 && right == hotels.size() - 1) {
        displaySortedHotels(hotels, "Rating (High to Low)");
    }
}

// Step 5: Sort hotels by distance (ascending) using STL sort
void sortHotelsByDistance(vector<Hotel>& hotels, bool displayResults) {
    if (hotels.empty()) {
        cout << "No hotels to sort.\n";
        return;
    }

    sort(hotels.begin(), hotels.end(), [](const Hotel& a, const Hotel& b) {
        return a.distance < b.distance;
    });

    if (displayResults) {
        displaySortedHotels(hotels, "Distance (Near to Far)");
    }
}
