#ifndef HOTEL_MANAGER_H
#define HOTEL_MANAGER_H

#pragma once

#include "Hotel.h"
#include <vector>

/**
 * @brief Prompts the user to enter hotel information and adds it to the list.
 *
 * @param hotels Reference to the list of hotels to which the new hotel will be added.
 */
void addHotel(std::vector<Hotel>& hotels);

/**
 * @brief Displays a list of all hotels with their details (ID, name, price, rating, distance).
 *
 * @param hotels The list of hotels to be displayed.
 */
void viewHotels(const std::vector<Hotel>& hotels);

#endif // HOTEL_MANAGER_H

