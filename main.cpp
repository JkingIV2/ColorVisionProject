
#include "ColorCollection.h"

#include <cctype>
#include <iostream>
#include <string>

using namespace std;

// Local UI/input helper prototypes
void printMenu();
int readIntInRange(const string& prompt, int minVal, int maxVal);
string trimWhitespace(const string& str);

int main() {
    ColorCollection colors;
    int visionMode = 4; // 1: Protanopia, 2: Deuteranopia, 3: Tritanopia, 4: All
    bool running = true;

    cout << "----- Website Color Checker: begin -----\n";
    cout << "\n";
    cout << "Welcome to the Website Color Checker! Here you can enter colors by using hexcode or RGB values\n";
    cout << "and check for potential issues across 3 different color blindness types to see if the colors you're using are creating\n";
    cout << "potential issues for some users with the most common forms of color blindness.\n";
    cout << "This program is meant to handle a small number of colors and is not suited for scientific work.\n";
    cout << "This program is best suited for quickly check color distances and contrasts in a very simple way.";

    while (running) {
        printMenu();
        int choice = readIntInRange("Select an option (1-6): ", 1, 6);

        switch (choice) {
            case 1: {
                cout << "Enter the color as a hex code (#RRGGBB or RRGGBB) or three RGB values (Ex: 30 144 255): ";
                string rawColor;
                getline(cin, rawColor);
                rawColor = trimWhitespace(rawColor);

                cout << "What is the name for this color? (Press Enter for a default name): ";
                string label;
                getline(cin, label);
                label = trimWhitespace(label);

                if (label.empty()) {
                    label = "Color_" + to_string(colors.size() + 1);
                }

                cout << "Enter the role of this color (bg, text, accent, or press Enter for any): ";
                string role;
                getline(cin, role);
                role = trimWhitespace(role);

                if (role.empty()) {
                    role = "any";
                }

                string reason;
                if (colors.addColor(rawColor, label, role, reason)) {
                    cout << "Added '" << label << "' successfully.\n";
                } else {
                    cout << "Could not add color (" << reason << "). Your existing colors are unchanged.\n";
                }
                break;
            }

            case 2: {
                int added = colors.loadSampleColors();
                cout << "Loaded " << added << " sample colors (total: " << colors.size() << ").\n";
                break;
            }

            case 3: {
                cout << "Vision Mode:\n"
                     << "  1. Protanopia (red-weak)\n"
                     << "  2. Deuteranopia (green-weak)\n"
                     << "  3. Tritanopia (blue-weak)\n"
                     << "  4. All Deficiency Modes + Standard Contrast\n";

                visionMode = readIntInRange("Choose mode (1-4): ", 1, 4);
                cout << "Active mode set to: " << modeName(visionMode) << "\n";
                break;
            }

            case 4: {
                if (colors.size() < 2) {
                    cout << "Please add at least 2 valid colors or load the sample colors first (currently "
                         << colors.size() << ").\n";
                } else {
                    colors.checkColorPairs(visionMode);
                }
                break;
            }

            case 5: {
                if (colors.size() < 2) {
                    cout << "Add at least 2 valid colors or load the sample colors before saving a report.\n";
                } else {
                    cout << "Enter a file folder name AND a filename (ex:, Reports/ColorCheckReport1.txt) (Using a file name already in use will replace it with the new file with the same name.): ";
                    string outFile;
                    getline(cin, outFile);
                    outFile = trimWhitespace(outFile);

                    if (outFile.empty()) {
                        cout << "Filename cannot be empty.\n";
                        break;
                    }

                    if (colors.saveReport(outFile, visionMode)) {
                        cout << "Report saved to '" << outFile << "'.\n";
                    } else {
                        cout << "Could not write to '" << outFile << "'.\n";
                    }
                }
                break;
            }

            case 6: {
                running = false;
                cout << "Exiting program, any saved folders and files should now be generated.\n";
                break;
            }

            default: {
                cout << "Unexpected selection.\n";
                break;
            }
        }
    }

    return 0;
}

void printMenu() {
    cout << "\n1. Add a color (Hex or RGB)\n"
         << "2. Load 8 test sample colors\n"
         << "3. Specify the color blindness type (do not change to check for all types)\n"
         << "4. Check color pairs for color separation scores and flags or warnings (tips on these are provided in the saved report)\n"
         << "5. Create a save file for this session.\n"
         << "6. Exit to finalize and access your save for this session.\n";
}

int readIntInRange(const string& prompt, int minVal, int maxVal) {
    int value = 0;

    while (true) {
        cout << prompt;

        if (cin >> value) {
            cin.ignore(10000, '\n');

            if (value >= minVal && value <= maxVal) {
                return value;
            }

            cout << "Please enter a number between " << minVal << " and " << maxVal << ".\n";
        } else {
            if (cin.eof()) {
                return maxVal;
            }

            cin.clear();
            cin.ignore(10000, '\n');
            cout << "You have entered an invalid input. Please enter a whole number.\n";
        }
    }
}

string trimWhitespace(const string& str) {
    size_t start = 0;

    while (start < str.length() && isspace(static_cast<unsigned char>(str[start]))) {
        start++;
    }

    size_t end = str.length();

    while (end > start && isspace(static_cast<unsigned char>(str[end - 1]))) {
        end--;
    }

    return str.substr(start, end - start);
}
