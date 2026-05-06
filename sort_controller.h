#ifndef SORT_CONTROLLER_H
#define SORT_CONTROLLER_H

#pragma once

#include "Hotel.h"
#include <vector>
#include <string>

/**
 * @brief Sorts the list of hotels by price in ascending order using Bubble Sort.
 *
 * @param hotels          List of hotels to sort.
 * @param displayResults  If true, displays the sorted result after sorting.
 */
void bubbleSortByPrice(std::vector<Hotel>& hotels, bool displayResults = true);

/**
 * @brief Sorts the list of hotels by rating in descending order using Merge Sort.
 *
 * @param hotels          List of hotels to sort.
 * @param left            Left index of the range to sort.
 * @param right           Right index of the range to sort.
 * @param displayResults  If true, displays the sorted result after sorting.
 */
void mergeSortByRating(std::vector<Hotel>& hotels, int left, int right, bool displayResults = true);

/**
 * @brief Merges two sorted sublists during merge sort.
 *
 * @param hotels  The full list of hotels.
 * @param left    Starting index of the first sublist.
 * @param mid     Ending index of the first sublist (midpoint).
 * @param right   Ending index of the second sublist.
 */
void merge(std::vector<Hotel>& hotels, int left, int mid, int right);

/**
 * @brief Sorts the list of hotels by distance from the city center in ascending order.
 *
 * @param hotels          List of hotels to sort.
 * @param displayResults  If true, displays the sorted result after sorting.
 */
void sortHotelsByDistance(std::vector<Hotel>& hotels, bool displayResults = true);

/**
 * @brief Displays a formatted table of hotel data after sorting.
 *
 * @param hotels        List of hotels to display.
 * @param sortCriteria  Description of the sorting method used (e.g., "Price", "Rating").
 */
void displaySortedHotels(const std::vector<Hotel>& hotels, const std::string& sortCriteria);

#endif // SORT_CONTROLLER_H

