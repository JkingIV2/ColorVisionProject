
#include "ColorCollection.h"

#include <cctype>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>

using namespace std;

bool ColorCollection::addColor(const string& rawInput, const string& label, const string& role, string& reason) {
    int r = 0;
    int g = 0;
    int b = 0;

    if (parseHexColor(rawInput, r, g, b) || parseRgbColor(rawInput, r, g, b)) {
        for (size_t i = 0; i < colors.size(); i++) {
            if (colors[i].r == r && colors[i].g == g && colors[i].b == b) {
                reason = "That RGB color is already in the collection, duplicates are not accepted.";
                return false;
            }
        }

        Color item;
        item.label = label;
        item.role = role;
        item.r = r;
        item.g = g;
        item.b = b;

        colors.push_back(item);
        return true;
    }

    reason = "use #RRGGBB / RRGGBB or three integers from 0 to 255";
    return false;
}

int ColorCollection::loadSampleColors() {
    string reason;
    int before = size();

    // Sample colors designed to demonstrate
    // contrast and color vision accessibility.

    addColor("#FFFFFF", "Pure_White_BG", "background color", reason);
    addColor("#1A1A1A", "Dark_Text", "text color", reason);

    addColor("#FF0000", "Alert_Red", "accent color", reason);
    addColor("#00FF00", "Greedy_Green", "accent color", reason);
    addColor("#0000FF", "Bold_Blue", "accent color", reason);
    addColor("#FFFF00", "HighViz_Yellow", "accent color", reason);

    addColor("#808080", "Muted_Gray", "any role", reason);
    addColor("#FF00FF", "Magenta", "accent color", reason);

    return size() - before;
}

int ColorCollection::size() const {
    return static_cast<int>(colors.size());
}

void ColorCollection::checkColorPairs(int mode) const {
    int totalPairs = 0;
    int riskyPairs = 0;
    double lowestRatio = 21.0;

    cout << "\n--- Color Pair Check (" << modeName(mode) << ") ---\n";
    cout << fixed << setprecision(2);

    for (int i = 0; i < size(); i++) {
        for (int j = i + 1; j < size(); j++) {
            totalPairs++;

            const Color& a = colors[i];
            const Color& b = colors[j];

            double contrast = computeContrastRatio(a, b);

            if (contrast < lowestRatio) {
                lowestRatio = contrast;
            }

            string rating = getContrastRating(contrast, a.role, b.role);
            bool flagged = false;

            cout << "\nPair: " << a.label << " (" << toHexString(a.r, a.g, a.b) << ")"
                 << " vs " << b.label << " (" << toHexString(b.r, b.g, b.b) << ")\n"
                 << "  Contrast Ratio: " << contrast << ":1  [" << rating << "]\n";

            if (contrast < 3.0) {
                flagged = true;
            }

            if (mode == 1 || mode == 4) {
                double d1 = calculateColorDifference(a, b, 1);
                cout << "  Protanopia separation score: " << d1 << "\n";

                if (d1 < 0.15) flagged = true;
            }

            if (mode == 2 || mode == 4) {
                double d2 = calculateColorDifference(a, b, 2);
                cout << "  Deuteranopia separation score: " << d2 << "\n";

                if (d2 < 0.15) flagged = true;
            }

            if (mode == 3 || mode == 4) {
                double d3 = calculateColorDifference(a, b, 3);
                cout << "  Tritanopia separation score: " << d3 << "\n";

                if (d3 < 0.15) flagged = true;
            }

            if (flagged) {
                riskyPairs++;
            }
        }
    }

    cout << "\nSummary: Evaluated " << totalPairs << " unique pair(s). "
         << "Lowest contrast: " << lowestRatio << ":1. "
         << "Number of flagged/risky pair(s) with warnings: " << riskyPairs << ".\n\n";
}

bool ColorCollection::saveReport(const string& filename, int mode) const {
    ofstream outFile(filename);

    if (!outFile.is_open()) {
        return false;
    }

    outFile << "Color Vision Report\n";
    outFile << "Mode: " << modeName(mode) << "\n";
    outFile << "Colors: " << size() << "\n\n";
    outFile << fixed << setprecision(2);

    for (int i = 0; i < size(); i++) {
        for (int j = i + 1; j < size(); j++) {
            const Color& a = colors[i];
            const Color& b = colors[j];

            double ratio = computeContrastRatio(a, b);
            string rating = getContrastRating(ratio, a.role, b.role);

            double d1 = 1.0, d2 = 1.0, d3 = 1.0;
            bool flagged = false;

            outFile << a.label << " (" << toHexString(a.r, a.g, a.b) << ") vs "
                    << b.label << " (" << toHexString(b.r, b.g, b.b) << ") - "
                    << "Contrast: " << ratio << ":1 - "
                    << rating << "\n";

            if (ratio < 3.0) {
                flagged = true;
            }

            if (mode == 1 || mode == 4) {
                d1 = calculateColorDifference(a, b, 1);
                outFile << "  Protanopia separation score: " << d1 << "\n";

                if (d1 < 0.15) flagged = true;
            }

            if (mode == 2 || mode == 4) {
                d2 = calculateColorDifference(a, b, 2);
                outFile << "  Deuteranopia separation score: " << d2 << "\n";

                if (d2 < 0.15) flagged = true;
            }

            if (mode == 3 || mode == 4) {
                d3 = calculateColorDifference(a, b, 3);
                outFile << "  Tritanopia separation score: " << d3 << "\n";

                if (d3 < 0.15) flagged = true;
            }

            if (flagged) {
                if (((mode == 1 || mode == 4) && d1 < 0.15) ||
                    ((mode == 2 || mode == 4) && d2 < 0.15)) {
                    outFile << "  Web tip: Red-green separation is low; pair status colors with icons, borders, or text labels rather than color alone.\n";
                }

                if ((mode == 1 || mode == 4) && d1 < 0.10) {
                    outFile << "  Web tip: Very low Protanopia separation (< 0.10); check red tones carefully since red can appear darkened to Protanopia viewers.\n";
                }

                if ((mode == 3 || mode == 4) && d3 < 0.15) {
                    outFile << "  Web tip: Tritanopia separation is low; increase brightness difference or add clear outlines.\n";
                }

                if (ratio < 1.5) {
                    outFile << "  Web tip: Very low contrast (< 1.5:1) means nearly identical brightness; these colors can blend in grayscale or glare.\n";
                }

                if (((a.role == "bg" && b.role == "text") ||
                     (a.role == "text" && b.role == "bg")) && ratio < 4.5) {
                    outFile << "  Web tip: This text/background combination fails WCAG AA for normal-sized text. Consider darkening the text or lightening the background.\n";
                }

                if (((a.role == "bg" && b.role == "accent") ||
                     (a.role == "accent" && b.role == "bg")) && ratio < 3.0) {
                    outFile << "  Web tip: Background/accent contrast is below 3.0:1; add a visible border or adjust lightness so buttons/links stand out.\n";
                }

                if (a.role == "accent" && b.role == "accent" && ratio < 3.0) {
                    outFile << "  Web tip: Two accent colors have low contrast (< 3.0:1); give them distinct shapes, icons, or labels so users do not confuse actions.\n";
                }

                if (((a.role == "bg" && b.role == "text") ||
                     (a.role == "text" && b.role == "bg")) && ratio >= 4.5 && ratio < 7.0) {
                    outFile << "  Web tip: Meets WCAG AA (4.5:1) for normal text; aim for 7.0:1 (AAA) for long reading or smaller fonts.\n";
                }

                if (ratio >= 3.0 && ratio < 4.5) {
                    outFile << "  Web tip: This contrast ratio meets the 3.0:1 threshold for qualifying large text and certain UI components, but not normal-sized text.\n";
                }
            }
        }
    }

    return true;
}

bool isValidChannel(int value) {
    return value >= 0 && value <= 255;
}

bool parseHexColor(const string& token, int& r, int& g, int& b) {
    string hex = token;

    if (!hex.empty() && hex[0] == '#') {
        hex = hex.substr(1);
    }

    if (hex.length() != 6) {
        return false;
    }

    for (size_t i = 0; i < hex.length(); i++) {
        if (!isxdigit(static_cast<unsigned char>(hex[i]))) {
            return false;
        }
    }

    r = stoi(hex.substr(0, 2), nullptr, 16);
    g = stoi(hex.substr(2, 2), nullptr, 16);
    b = stoi(hex.substr(4, 2), nullptr, 16);

    return isValidChannel(r) && isValidChannel(g) && isValidChannel(b);
}

bool parseRgbColor(const string& line, int& r, int& g, int& b) {
    string normalized = line;

    for (size_t i = 0; i < normalized.length(); i++) {
        if (normalized[i] == ',') {
            normalized[i] = ' ';
        }
    }

    stringstream ss(normalized);
    string extra;

    if (!(ss >> r >> g >> b)) {
        return false;
    }

    if (ss >> extra) {
        return false;
    }

    return isValidChannel(r) && isValidChannel(g) && isValidChannel(b);
}

string toHexString(int r, int g, int b) {
    const char hexDigits[] = "0123456789ABCDEF";

    string result = "#";
    result += hexDigits[(r >> 4) & 0x0F];
    result += hexDigits[r & 0x0F];
    result += hexDigits[(g >> 4) & 0x0F];
    result += hexDigits[g & 0x0F];
    result += hexDigits[(b >> 4) & 0x0F];
    result += hexDigits[b & 0x0F];

    return result;
}

double computeRelativeLuminance(int r, int g, int b) {
    auto linearize = [](int channel) -> double {
        double s = channel / 255.0;

        if (s <= 0.04045) {
            return s / 12.92;
        }

        return pow((s + 0.055) / 1.055, 2.4);
    };

    double rl = linearize(r);
    double gl = linearize(g);
    double bl = linearize(b);

    return 0.2126 * rl + 0.7152 * gl + 0.0722 * bl;
}

double computeContrastRatio(const Color& a, const Color& b) {
    double lumA = computeRelativeLuminance(a.r, a.g, a.b);
    double lumB = computeRelativeLuminance(b.r, b.g, b.b);

    double lighter = lumA;
    double darker = lumB;

    if (lumB > lumA) {
        lighter = lumB;
        darker = lumA;
    }

    return (lighter + 0.05) / (darker + 0.05);
}

void simulateColorVision(int r, int g, int b, int mode,
                         int& simR, int& simG, int& simB) {
    if (mode == 1) {
        // Protanopia
        simR = static_cast<int>(0.567 * r + 0.433 * g);
        simG = static_cast<int>(0.558 * r + 0.442 * g);
        simB = static_cast<int>(0.242 * g + 0.758 * b);
    } else if (mode == 2) {
        // Deuteranopia
        simR = static_cast<int>(0.625 * r + 0.375 * g);
        simG = static_cast<int>(0.700 * r + 0.300 * g);
        simB = static_cast<int>(0.300 * g + 0.700 * b);
    } else if (mode == 3) {
        // Tritanopia
        simR = static_cast<int>(0.950 * r + 0.050 * g);
        simG = static_cast<int>(0.433 * g + 0.567 * b);
        simB = static_cast<int>(0.475 * g + 0.525 * b);
    } else {
        simR = r;
        simG = g;
        simB = b;
    }
}

double calculateColorDifference(const Color& a, const Color& b, int mode) {
    int r1 = 0, g1 = 0, b1 = 0;
    int r2 = 0, g2 = 0, b2 = 0;

    simulateColorVision(a.r, a.g, a.b, mode, r1, g1, b1);
    simulateColorVision(b.r, b.g, b.b, mode, r2, g2, b2);

    double dr = (r1 - r2) / 255.0;
    double dg = (g1 - g2) / 255.0;
    double db = (b1 - b2) / 255.0;

    return sqrt(dr * dr + dg * dg + db * db);
}

string getContrastRating(double ratio, const string& roleA, const string& roleB) {
    bool isTextBackgroundPair =
        (roleA == "bg" && roleB == "text") ||
        (roleA == "text" && roleB == "bg");

    if (!isTextBackgroundPair) {
        if (ratio >= 3.0) {
            return "Good color separation";
        }

        return "Low color separation";
    }

    if (ratio >= 4.5) {
        return "Strong (WCAG AA for normal text)";
    } else if (ratio >= 3.0) {
        return "Moderate (Suitable for qualifying large text)";
    } else {
        return "Low / Poor (Below WCAG AA text contrast)";
    }
}

string modeName(int mode) {
    switch (mode) {
        case 1: return "Protanopia";
        case 2: return "Deuteranopia";
        case 3: return "Tritanopia";
        default: return "All Deficiency Modes + Standard Contrast";
    }
}
