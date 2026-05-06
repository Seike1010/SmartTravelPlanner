#include <iostream>
#include <vector>
#include <map>
#include <string>
#include <limits>

#include "hotel_manager.h"
#include "sort_controller.h"
#include "search_engine.h"
#include "budget_optimizer.h"
#include "path_finder.h"
#include "file_io.h"

using namespace std;

//Display the main menu options
void showMenu() {
    cout << "\n===== Smart Travel Planner =====\n";
    cout << "1. Add Hotel\n";
    cout << "2. View All Hotels\n";
    cout << "3. Sort Hotels by Price (Bubble Sort)\n";
    cout << "4. Sort Hotels by Rating (Merge Sort)\n";
    cout << "5. Sort Hotels by Distance\n";
    cout << "6. Search Hotel by Name\n";
    cout << "7. Select Optimal Hotels Within Budget (Knapsack)\n";
    cout << "8. Add Path Between Destinations\n";
    cout << "9. Find Shortest Path Between Destinations (Dijkstra)\n";
    cout << "10. Find All-Pairs Shortest Paths (Floyd-Warshall)\n";
    cout << "11. Save Data to File\n";
    cout << "12. Load Data from File\n";
    cout << "13. Exit\n";
    cout << "Enter your choice: ";
}

int main() {
    vector<Hotel> hotels;                  // Store hotel data
    map<string, Destination> graph;       // Store travel graph data (for pathfinding)
    int choice;

    //Main menu loop
    do {
        showMenu();
        cin >> choice;

        switch (choice) {
            //Add a new hotel
            case 1:
                addHotel(hotels);
                break;

            //View all added hotels
            case 2:
                viewHotels(hotels);
                break;

            //Sort hotels by price using Bubble Sort
            case 3:
                bubbleSortByPrice(hotels);
                break;

            //Sort hotels by rating using Merge Sort
            case 4:
                mergeSortByRating(hotels, 0, hotels.size() - 1);
                break;

            //Sort hotels by distance (can be selection sort or similar)
            case 5:
                sortHotelsByDistance(hotels);
                break;

            //Search hotel by name using Binary Search (after sorting by name)
            case 6: {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                string name;
                cout << "Enter hotel name to search: ";
                if (!getline(cin, name)) {
                    cin.clear();
                    cerr << "Input error occurred!\n";
                    break;
                }

                sortHotelsByName(hotels); // Required before binary search
                int index = binarySearchByName(hotels, name);

                if (index != -1) {
                    displayHotelDetails(hotels[index]);
                } else {
                    cout << "Hotel not found.\n";
                }

                cout << "Press Enter to continue...";
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                break;
            }

            //Optimize hotel selection within budget using Knapsack
            case 7: {
                double budget, minRating;
                cout << "Enter budget: ";
                cin >> budget;
                cout << "Enter minimum rating per night: ";
                cin >> minRating;
                optimiseHotels(hotels, budget, minRating);
                break;
            }

            //Add edge/path between two destinations
            case 8: {
                string src, dest;
                double distance;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Enter source destination: ";
                getline(cin, src);
                cout << "Enter target destination: ";
                getline(cin, dest);
                cout << "Enter distance: ";
                cin >> distance;
                addPath(graph, src, dest, distance);
                break;
            }

            //Find shortest path between two destinations using Dijkstra's algorithm
            case 9: {
                string start, end;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Enter start destination: ";
                getline(cin, start);
                cout << "Enter end destination: ";
                getline(cin, end);
                findShortestPath(graph, start, end);
                break;
            }

            //Find all-pairs shortest paths using Floyd-Warshall
            case 10:
                findAllPairsShortestPaths(graph);
                break;

            //Save hotel and graph data to a text file
            case 11:
                if (saveDataAsText(hotels, graph)) {
                    cout << "Data saved to text file successfully." << endl;
                } else {
                    cerr << "Failed to save data to text file!" << endl;
                }
                break;

            //Load hotel and graph data from a text file
            case 12:
                if (loadDataFromText(hotels, graph)) {
                    cout << "Data loaded from text file successfully." << endl;
                } else {
                    cerr << "Failed to load data from text file!" << endl;
                }
                break;

            //Exit the program
            case 13:
                cout << "Exiting program. Goodbye!\n";
                break;

            // Handle invalid input
            default:
                cout << "Invalid choice. Please try again.\n";
                break;
        }

    } while (choice != 13);

    return 0;
}
