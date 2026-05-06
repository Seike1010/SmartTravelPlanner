#ifndef HOTEL_H
#define HOTEL_H

#pragma once
#include <string>

/**
 * @brief A simple data structure representing a hotel.
 */
struct Hotel {
    int id;                 // Unique identifier for the hotel
    std::string name;       // Name of the hotel
    double price;           // Price per night (in RM)
    double rating;          // Rating out of 5.0
    double distance;        // Distance from the city center (in kilometers)
};

#endif // HOTEL_H
