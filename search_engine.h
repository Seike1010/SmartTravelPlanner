#ifndef SEARCH_ENGINE_H
#define SEARCH_ENGINE_H

#include "Hotel.h"
#include <vector>
#include <string>

/**
 * @brief Sorts the hotel list in ascending order by name.
 *        Required before using binary search.
 *
 * @param hotels  The list of hotels to be sorted.
 */
void sortHotelsByName(std::vector<Hotel>& hotels);

/**
 * @brief Searches for a hotel by name using binary search.
 *        Assumes the hotel list has already been sorted by name.
 *
 * @param hotels  The sorted list of hotels.
 * @param target  The name of the hotel to search for.
 * @return The index of the hotel if found; -1 otherwise.
 */
int binarySearchByName(const std::vector<Hotel>& hotels, const std::string& target);

/**
 * @brief Displays detailed information about a single hotel.
 *
 * @param hotel  The hotel whose details are to be displayed.
 */
void displayHotelDetails(const Hotel& hotel);

#endif // SEARCH_ENGINE_H

