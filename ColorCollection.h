
#ifndef COLOR_COLLECTION_H
#define COLOR_COLLECTION_H

#include <string>
#include <vector>

struct Color {
    std::string label;
    std::string role; // e.g., "bg", "text", "accent", "any"
    int r = 0;
    int g = 0;
    int b = 0;
};

class ColorCollection {
private:
    std::vector<Color> colors;

public:
    bool addColor(const std::string& rawInput, const std::string& label, const std::string& role, std::string& reason);

    int loadSampleColors();
    int size() const;

    bool saveReport(const std::string& filename, int mode) const;
    void checkColorPairs(int mode) const;
};

// Function prototypes
bool isValidChannel(int value);
bool parseHexColor(const std::string& token, int& r, int& g, int& b);
bool parseRgbColor(const std::string& line, int& r, int& g, int& b);
std::string toHexString(int r, int g, int b);
double computeRelativeLuminance(int r, int g, int b);
double computeContrastRatio(const Color& a, const Color& b);
void simulateColorVision(int r, int g, int b, int mode, int& simR, int& simG, int& simB);
double calculateColorDifference(const Color& a, const Color& b, int mode);
std::string getContrastRating(double ratio, const std::string& roleA, const std::string& roleB);
std::string modeName(int mode);

#endif
