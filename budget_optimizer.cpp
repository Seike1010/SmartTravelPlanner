#include "budget_optimizer.h"
#include <iostream>
#include <iomanip>
#include <algorithm>

using namespace std;

// Function to display the final selection of hotels with total cost and rating
void displayOptimalSelection(const vector<Hotel>& selectedHotels, double totalRating, double totalCost) {
    if (selectedHotels.empty()) {
        cout << "No hotels selected within the given budget and rating constraints.\n";
        return;
    }

    cout << "\n=== Optimal Hotel Selection ===\n";
    cout << left << setw(5) << "ID"
         << setw(25) << "Name"
         << setw(10) << "Price"
         << setw(10) << "Rating" << endl;
    cout << string(50, '-') << endl;

    // Print each selected hotel's details
    for (const auto& hotel : selectedHotels) {
        cout << left << setw(5) << hotel.id
             << setw(25) << hotel.name
             << setw(10) << fixed << setprecision(2) << hotel.price
             << setw(10) << setprecision(1) << hotel.rating << endl;
    }

    cout << string(50, '-') << endl;
    // Print summary statistics
    cout << "Total hotels selected: " << selectedHotels.size() << endl;
    cout << "Total cost: " << fixed << setprecision(2) << totalCost << endl;
    cout << "Total rating: " << fixed << setprecision(1) << totalRating << endl;
    cout << "Average rating: " << fixed << setprecision(1)
         << (totalRating / selectedHotels.size()) << endl;
    cout << endl;
}

// Function to select the optimal set of hotels within a given budget and rating requirement
void optimiseHotels(vector<Hotel>& hotels, double budget, double minRating) {
    // Step 1: Filter hotels that meet the minimum rating requirement
    vector<Hotel> validHotels;
    copy_if(hotels.begin(), hotels.end(), back_inserter(validHotels),
        [minRating](const Hotel& h) { return h.rating >= minRating; });

    if (validHotels.empty()) {
        cout << "No hotels meet the minimum rating requirement of " << minRating << ".\n";
        return;
    }

    int n = validHotels.size();
    int intBudget = static_cast<int>(budget);  // Convert budget to integer for DP indexing

    // Step 2: Initialize DP tables
    // dp[i][j] stores the max total rating from first i hotels with budget j
    vector<vector<double>> dp(n + 1, vector<double>(intBudget + 1, 0.0));

    // selected[i][j] keeps track of whether hotel i is selected at budget j
    vector<vector<bool>> selected(n + 1, vector<bool>(intBudget + 1, false));


    // Step 3: Fill DP table using 0/1 knapsack logic
    for (int i = 1; i <= n; ++i) {
        int price = static_cast<int>(validHotels[i - 1].price);
        double rating = validHotels[i - 1].rating;

        for (int j = 1; j <= intBudget; ++j) {
            // If we can afford the hotel and it increases total rating, select it
            if (price <= j && dp[i - 1][j - price] + rating > dp[i - 1][j]) {
                dp[i][j] = dp[i - 1][j - price] + rating;
                selected[i][j] = true;
            } else {
                // Otherwise, carry forward the previous best result
                dp[i][j] = dp[i - 1][j];
            }
        }
    }

    // Step 4: Backtrack to find which hotels were selected
    vector<Hotel> selectedHotels;
    double totalCost = 0.0;
    double totalRating = 0.0;
    int remainingBudget = intBudget;

    for (int i = n; i > 0 && remainingBudget > 0; --i) {
        if (selected[i][remainingBudget]) {
            selectedHotels.push_back(validHotels[i - 1]);
            totalCost += validHotels[i - 1].price;
            totalRating += validHotels[i - 1].rating;
            remainingBudget -= static_cast<int>(validHotels[i - 1].price);
        }
    }

    // Step 5: Reverse the selected list to maintain original selection order
    reverse(selectedHotels.begin(), selectedHotels.end());

    // Step 6: Display results
    displayOptimalSelection(selectedHotels, totalRating, totalCost);
}
