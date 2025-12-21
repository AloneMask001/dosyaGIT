/*
 * Project: F1 Qualifying Simulator
 * Language: C++
 * Features: unordered_map, vector sorting, input validation, dynamic memory management.
 * Description: A console-based simulation of an F1 qualifying session where users can 
 * update lap times, report crashes, and view the final sorted grid.
 */

#include <iostream>
#include <unordered_map> // Used for fast O(1) access to driver data
#include <string>
#include <vector>
#include <algorithm>     // Required for the 'sort' function
#include <iomanip>       // Required for output formatting (setw, setprecision)
#include <limits>        // Required for clearing input buffer (cin.ignore)

using namespace std;

// --- HELPER FUNCTION ---
// Comparator function for std::sort.
// Returns true if driver1 is faster (smaller time) than driver2.
bool checkFaster(const pair<string, double>& driver1, const pair<string, double>& driver2) {
    return driver1.second < driver2.second; 
}

// Function to display the map content directly.
// Note: unordered_map does not guarantee any specific order.
void displayLiveTiming(const unordered_map<string, double>& grid) {
    cout << "\n========================================" << endl;
    cout << "       LIVE TIMING BOARD (UNSORTED)" << endl;
    cout << "========================================" << endl;
    cout << left << setw(15) << "DRIVER" << " | " << "TIME" << endl;
    cout << "----------------------------------------" << endl;
    
    for (auto driver : grid) {
        cout << left << setw(15) << driver.first 
             << " | " << fixed << setprecision(3) << driver.second << endl;
    }
    cout << "----------------------------------------" << endl;
}

// Populates the map with initial dummy data for the grid.
void initializeGrid(unordered_map<string, double>& grid) {
    // Red Bull
    grid["Verstappen"] = 1.121; grid["Perez"]      = 1.129;
    // McLaren
    grid["Norris"]     = 1.122; grid["Piastri"]    = 1.124;
    // Ferrari
    grid["Leclerc"]    = 1.123; grid["Sainz"]      = 1.125;
    // Mercedes
    grid["Hamilton"]   = 1.126; grid["Russell"]    = 1.128; 
    // Aston Martin
    grid["Alonso"]     = 1.127; grid["Stroll"]     = 1.135;
    // RB
    grid["Tsunoda"]    = 1.134; grid["Ricciardo"]  = 1.136;
    // Haas
    grid["Hulkenberg"] = 1.138; grid["Magnussen"]  = 1.140;
    // Williams
    grid["Albon"]      = 1.137; grid["Sargeant"]   = 1.145;
    // Alpine
    grid["Gasly"]      = 1.139; grid["Ocon"]       = 1.141;
    // Sauber
    grid["Bottas"]     = 1.144; grid["Zhou"]       = 1.146;
}

int main() {
    // Key: Driver Name (string), Value: Lap Time (double)
    unordered_map<string, double> polepos;
    
    // Load initial data
    initializeGrid(polepos);

    // ASCII Art Header
    cout << R"(
    ______ __  
    |  ____/_ | 
    | |__   | | 
    |  __|  | | 
    | |     | | 
    |_|     |_| 

    _____ _____ __  __ _    _ _      _  _______ ____  _____  
    / ____|_   _|  \/  | |  | | |    / \|__   __/ __ \|  __ \ 
    | (___   | | | \  / | |  | | |   / _ \  | | | |  | | |__) |
    \___ \  | | | |\/| | |  | | |  / / \ \ | | | |  | |  _  / 
    ____) |_| |_| |  | | |__| | |____ /   \ \| | | |__| | | \ \ 
    |_____/|_____|_|  |_|\____/|______/_/   \_\_|  \____/|_|  \_\
                    F1 QUALIFYING SIMULATOR v1.0
                                                                
    )" << endl;

    bool sessionActive = true;

    // --- MAIN GAME LOOP ---
    while (sessionActive) {
        int choice;
        cout << "\n--- CONTROL PANEL ---" << endl;
        cout << "1. Show Current Grid (Unsorted)" << endl;
        cout << "2. Update Lap Time (Sector Purple)" << endl;
        cout << "3. Report Crash (Red Flag)" << endl;
        cout << "4. PREVIEW Leaderboard (Sorted)" << endl; 
        cout << "5. FINISH & EXIT" << endl; 
        cout << "Select Action: ";
        
        // --- INPUT VALIDATION ---
        // Checks if the user entered a valid integer.
        // Prevents infinite loops if characters are entered.
        if (!(cin >> choice)) {
            cout << "\n!!! Invalid Input! Please enter a number. !!!" << endl;
            cin.clear(); // Clear error flags
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Discard bad input
            continue; // Restart the loop
        }

        if (choice == 1) {
            // Display raw map data
            displayLiveTiming(polepos);
        }
        else if (choice == 2) {
            string name;
            double time;
            cout << "Enter Driver Name: ";
            cin >> name;
            
            // Check if driver exists in the map
            if (polepos.find(name) != polepos.end()) {
                cout << "Enter New Time: ";
                
                // Validate time input (must be a number)
                while(!(cin >> time)) {
                    cout << "Invalid time! Enter a number: ";
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                }

                // Logic: Only update if the new time is faster (smaller)
                if (time < polepos[name]) {
                    polepos[name] = time;
                    cout << ">> SECTOR UPDATE: " << name << " is now faster!" << endl;
                } else {
                    cout << ">> No improvement for " << name << "." << endl;
                }
            } else {
                cout << "!! ERROR: Driver not found in the session." << endl;
            }
        }
        else if (choice == 3) {
            string name;
            cout << "Who crashed? ";
            cin >> name;

            // .erase() returns 1 if successful, 0 if key not found
            if (polepos.erase(name)) { 
                cout << ">> RED FLAG: " << name << " is OUT of the session." << endl;
            } else {
                cout << "!! ERROR: Driver already out or does not exist." << endl;
            }
        }
        else if (choice == 4) {
            // --- PREVIEW MODE ---
            // Create a temporary vector to sort and display without ending the session.
            vector<pair<string, double>> tempGrid;
            
            // Copy data from map to vector
            for (auto driver : polepos) {
                tempGrid.push_back(driver);
            }
            
            // Sort using custom comparator
            sort(tempGrid.begin(), tempGrid.end(), checkFaster);
            
            cout << "\n--- CURRENT STANDINGS (SESSION LIVE) ---" << endl;
            int p = 1;
            for(auto d : tempGrid) {
                cout << "P" << p << ": " << d.first << " (" << d.second << ")" << endl;
                p++;
            }
        }
        else if (choice == 5) {
            // Exit the loop
            cout << "Chequered Flag! Session Ending..." << endl;
            sessionActive = false; 
        }
        else {
            cout << "Invalid selection. Please choose 1-5." << endl;
        }
    }

    // --- FINAL CLASSIFICATION ---
    // Transfer all remaining drivers to a vector for final sorting.
    vector<pair<string, double>> finalGrid;
    
    for (auto driver : polepos) {
        finalGrid.push_back(driver);
    }

    // Sort the final grid based on lap times
    sort(finalGrid.begin(), finalGrid.end(), checkFaster);

    // Display the official results
    cout << "\n\n";
    cout << "########################################" << endl;
    cout << "     OFFICIAL FINAL CLASSIFICATION      " << endl;
    cout << "########################################" << endl;
    
    int pos = 1;
    for (auto driver : finalGrid) {
        cout << "P" << left << setw(2) << pos << " | " 
             << left << setw(15) << driver.first 
             << " | " << fixed << setprecision(3) << driver.second << endl;
        
        // Highlight Pole Position
        if (pos == 1) {
             cout << "----------------------------------------" << endl;
        }
        pos++;
    }
    cout << "########################################" << endl;

    return 0;
}
