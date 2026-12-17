#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <limits>

using namespace std;

// I created the GroceryTracker class to encapsulate all the data and functions.
// This fulfills the rubric requirement to include at least one class with public and private sections.
class GroceryTracker {
private:
    // I used a std::map because it automatically keeps the keys (item names) in alphabetical order.
    // The string is the item name, and the int is the frequency count.
    map<string, int> itemFrequencies;

    // I hardcoded the file names here as private strings to keep the code clean.
    string inputFileName = "CS210_Project_Three_Input_File.txt";
    string backupFileName = "frequency.dat";

public:
    // This function reads the input file and populates the map.
    // It also calls the function to create the backup file.
    void LoadData() {
        ifstream inputFile(inputFileName);
        string item;

        // Basic error handling to make sure the file actually exists before trying to read it.
        if (!inputFile.is_open()) {
            cerr << "Error: Could not open " << inputFileName << ". Please ensure the file is in the correct directory." << endl;
            return;
        }

        // I use a while loop with the extraction operator (>>) to read the file word by word.
        // Each time a word is read, I use it as the key in the map and increment its value.
        while (inputFile >> item) {
            itemFrequencies[item]++;
        }
        inputFile.close();

        // Once the data is loaded into the map, I immediately create the backup file.
        CreateBackupFile();
    }

    // This function creates the frequency.dat file required by the assignment.
    void CreateBackupFile() {
        ofstream outputFile(backupFileName);

        // Error handling for the output file.
        if (!outputFile.is_open()) {
            cerr << "Error: Could not create " << backupFileName << endl;
            return;
        }

        // I use a range-based for loop to iterate through the map.
        // The pair.first is the item name, and pair.second is the frequency count.
        for (const auto& pair : itemFrequencies) {
            outputFile << pair.first << " " << pair.second << endl;
        }
        outputFile.close();
    }

    // --- MENU OPTION ONE ---
    // Prompts the user for an item and returns its frequency.
    void GetFrequency() {
        string itemToFind;
        cout << "Enter the item you wish to look for: ";
        cin >> itemToFind;

        // I use the find() function to check if the item exists in the map.
        // If find() does not return the end of the map, the item exists.
        if (itemFrequencies.find(itemToFind) != itemFrequencies.end()) {
            cout << itemToFind << " appears " << itemFrequencies[itemToFind] << " time(s)." << endl;
        }
        else {
            // If the item is not found, the frequency is 0.
            cout << itemToFind << " appears 0 time(s)." << endl;
        }
    }

    // --- MENU OPTION TWO ---
    // Prints a list of all items and their frequencies.
    void PrintAllFrequencies() {
        cout << "\n--- Item Frequencies ---" << endl;

        // Iterating through the map again. Because it's a map, the items print alphabetically.
        for (const auto& pair : itemFrequencies) {
            cout << pair.first << " " << pair.second << endl;
        }
        cout << "------------------------" << endl;
    }

    // --- MENU OPTION THREE ---
    // Prints a text-based histogram using asterisks.
    void PrintHistogram() {
        cout << "\n--- Item Histogram ---" << endl;

        for (const auto& pair : itemFrequencies) {
            cout << pair.first << " ";

            // I use a for loop that runs 'pair.second' (the frequency) times.
            // Each iteration prints a single asterisk.
            for (int i = 0; i < pair.second; ++i) {
                cout << "*";
            }
            cout << endl; // Move to the next line after printing the asterisks for this item.
        }
        cout << "----------------------" << endl;
    }

    // --- MENU OPTION FOUR ---
    // Exits the program.
    void ExitProgram() {
        cout << "Exiting program. Goodbye!" << endl;
    }

    // This function simply displays the menu options to the user.
    void DisplayMenu() {
        cout << "\n=== Corner Grocer Menu ===" << endl;
        cout << "1. Search for an item's frequency" << endl;
        cout << "2. Print all item frequencies" << endl;
        cout << "3. Print frequency histogram" << endl;
        cout << "4. Exit" << endl;
        cout << "Enter your choice (1-4): ";
    }

    // --- OPTIONAL CHALLENGE: INPUT VALIDATION ---
    // I implemented this function to handle invalid user input (like typing a letter instead of a number).
    int GetValidMenuChoice() {
        int choice;

        // The while loop continues as long as the input fails OR is outside the 1-4 range.
        while (!(cin >> choice) || choice < 1 || choice > 4) {
            cout << "Invalid input. Please enter a number between 1 and 4: ";

            // cin.clear() resets the error flag so we can try reading input again.
            cin.clear();

            // cin.ignore() discards the bad input that is currently stuck in the buffer.
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        return choice;
    }
};

int main() {
    // Instantiate the tracker object.
    GroceryTracker tracker;

    // Load the data from the file and generate the backup file before showing the menu.
    tracker.LoadData();

    int choice = 0;

    // This while loop keeps the program running until the user enters '4' to exit.
    while (choice != 4) {
        tracker.DisplayMenu();
        choice = tracker.GetValidMenuChoice(); // Get validated input

        // I used a switch statement to handle the user's menu choice efficiently.
        switch (choice) {
        case 1:
            tracker.GetFrequency();
            break;
        case 2:
            tracker.PrintAllFrequencies();
            break;
        case 3:
            tracker.PrintHistogram();
            break;
        case 4:
            tracker.ExitProgram();
            break;
        }
    }

    return 0;
}