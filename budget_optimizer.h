#ifndef BUDGET_OPTIMIZER_H
#define BUDGET_OPTIMIZER_H

#pragma once

#include "Hotel.h"
#include <vector>
#include <string>

/**
 * @brief Selects an optimal subset of hotels within a given budget while meeting a minimum rating requirement.
 *        Uses a 0/1 Knapsack dynamic programming approach to maximize the total rating.
 *
 * @param hotels       List of all available hotels.
 * @param budget       Maximum budget allowed.
 * @param minRating    Minimum acceptable rating per hotel.
 */
void optimiseHotels(std::vector<Hotel>& hotels, double budget, double minRating);

/**
 * @brief Displays the list of hotels selected by the optimizer, including total cost and average rating.
 *
 * @param selectedHotels  Vector of hotels that were selected.
 * @param totalRating     Sum of ratings for the selected hotels.
 * @param totalCost       Total cost of all selected hotels.
 */
void displayOptimalSelection(const std::vector<Hotel>& selectedHotels, double totalRating, double totalCost);

#endif // BUDGET_OPTIMIZER_H
