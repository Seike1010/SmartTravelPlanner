#ifndef FILE_IO_H
#define FILE_IO_H

#include "Hotel.h"
#include "path_finder.h"
#include <vector>
#include <map>
#include <string>

/**
 * @brief Saves hotel data and destination graph to a text file.
 *
 * @param hotels    A list of hotels to be saved.
 * @param graph     A map representing the destination graph and distances.
 * @param filename  The name of the file to save data to. Defaults to "travel_data.txt".
 * @return true if the data was saved successfully; false otherwise.
 */
bool saveDataAsText(const std::vector<Hotel>& hotels,
                   const std::map<std::string, Destination>& graph,
                   const std::string& filename = "travel_data.txt");

/**
 * @brief Loads hotel data and destination graph from a text file.
 *
 * @param hotels    A reference to the vector where loaded hotel data will be stored.
 * @param graph     A reference to the map where the destination graph will be stored.
 * @param filename  The name of the file to load data from. Defaults to "travel_data.txt".
 * @return true if the data was loaded successfully; false otherwise.
 */
bool loadDataFromText(std::vector<Hotel>& hotels,
                     std::map<std::string, Destination>& graph,
                     const std::string& filename = "travel_data.txt");

/**
 * @brief Checks whether the given file exists.
 *
 * @param filename  The name of the file to check.
 * @return true if the file exists; false otherwise.
 */
bool fileExists(const std::string& filename);

#endif // FILE_IO_H
