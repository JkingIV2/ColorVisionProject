# RBG Color Blindness Checker

## User inputs colors or color values for two colors and the program attempts to distinguish simple color blindness.

**version 1.0**

The end user is guided to one of two resources to derive the colors they are having trouble seeing on their device. The end user will then enter the RBG values for those two colors and the program will describe if the end user may have trouble with common types of red-green (Deuteranopia/Protanopia) color blindess.

Future iterations are intended to check more color blind RBG values than just the above and require less technical inputs
like RBG values, from the end user and perhaps asking them to only enter a URL or something that can be copy and pasted easily.

**version 2.0**

Updates:

Checks more different types of color blindness using Euclidean Color Distance "colorDistance():" & "evaluateColor():"
1) Red-Green Blindness (Protanopia / Deuteranopia)
2) Red-Green Weakness (Protanomaly / Deuteranomaly)
3) Blue-Yellow Blindness (Tritanopia)

Checks for low contrast color issues (Achromatopsia) or connfirms high contrast.

Allows user to enter Hex codes, RGB values, or color names (these are later broken down in to RGB values)
parseColorInput():

Logs and Exports Session infomration to "color_safety_log.txt"

Future iterations still aim to make the program easier for end users to use with less inputs or moments for inputs and then recommendations the user should consider to implement so that they can see more colors when using their web browser or web sites. This would require the program to check more types of color blindness or record more data about the end user and have a better "scoring" of the user to better define their color blindness/weaknesses.

Bug:
potential infinite loop occurs if the user enters "255 0 blue"

Change Consideration:
Simplify the prompt, take out the "enter a Hexcode or RGB value"
limit the user to only using named colors from a set and then instead ask, a yes or no prompt for a few different hues....if the goal of "what colors are you having trouble seeing" is the question/problem we're trying to solve. 

**version 3.0**
V3.0 is essentially a full redesign from both versions 1 and 2 for several reasons. 
1) Implementing new course content.
2) Addressing a different but similar problem for a different but similar user.
3) "Bulletproofing" the code so that the user cannot break the program and eliminate the infinite loop scenarios from V2.
4) Added a feature to save color comparison information to a file although with a cavet that in Browser.cpp the file is best save to a folder by the user when they enter "foldername/filename.txt" at the prompt and then exit the program.
5) New feature: an option to load 8 colors that shows what the program can test for in it's current state.

The similar but different problem: What issues can web page designers avoid with regards to users with color blindness? Identify potentially problematic color combinations when designing websites.

The similar but different user: web page designers whom ultimately affect more users than the number of users who could potentially user a program like this one.

Primary Purpose:
Standard contrast checking -> Measure the difference in luminance between two colors to determine whether they have enough contrast.

Color vision deficiency check -> attempts to check how different colors may appear to individuals with Protanopia, Deuteranopia and Tritanopia.

--- User's typical experience---
The user is guided through a menu of options where they can enter RGB values or a hexcode to input colors, name a possible label for them and a role and compare them. Once colors are entered, they can be compared and that comparison information can be saved for later use.

---In terms of the underlying math---
When it comes to determining "are these colors different enough?" or "is there enough contrast between these two?" it's not the most scientific way to answer those questions because there are so many different ways to answer that question for so many different users with various color blindness types and variations.

---Other limitations or potential problems with this program---
The comparison tool scales with the number of possible unique pairs and it would not be recommended to compare more than 10 colors at a time as the amount of text would be a bit cumbersome and likely the actual answer that user is looking for is better suited to using a more in depth analysis tool. (Though that's not to say this program could be later adjusted to handle that situtation better in the future.) This is program is best answering "If I have two colors that will be close to each other or potentially on top of each other, are there potential issues with them?"

---A note on how each file interplays with each other---
(ColorColleciton.h)
Defines: 
"Color" struct (label, role, r, g, b)
"ColorCollection" class (private std::vector<Color> colors) and public member functions and prototypes.

(ColorCollection.cpp)
Implements every "ColorCollection" member function and every color, math and report function

(main.cpp)
Owns the while loop, switch statement, and "readIntInRange" and "trimWhitespace".

--- Detailed User Journey and what the program is doing ---
Upon running the program begins with "int visionMode = 4" meaning our color comparison will look at "All Deficiency Modes + Standard Contrast". "ColorCollection color" starts empty at 0. The user sees the welcome message with a brief explanation of the program and shows a menu of options (1-6).

The program essentially does nothing when "color" = 0 thus, the user can either use the option to load a preset of colors to see how the program responds or the user can enter colors using option 1. When the user wants to manually enter information for colors they are prompted to enter either hexcode (#RRGGBB or RRGGBB) or RGB values (000 000 000), then a prompt ["What is the name for this color" (Press Enter for a default name:)]. If the user presses enter without entering information then by default the "color" will be named "Color_1" and subsequent unnamed colors will be "Color_2", "Color_3" and so on, then the "role" of the color is meant to describe "what is this color being used for?" however it is not nessicary and is mainly meant for the user to help them see the subsequent report later in a better more underdtandable way (ex:TEXT_WHITE (#RRGGBB) or Color1 (#RRGGBB)).

IF the user wishes to specifically select a color blindness check then they would select option 3, visionMode would change to that mode and when the comparison occurs it would only show information for that specific color blindness score. Otherwise it stays in visionMode = 4 (All Deficiency Modes +Standard Contrast)

Selecting option 4 once colors have been inputted then the "checkColorPairs" would check for the number of unique pairs. For example if the user created 4 colors (Color_1, Color_2, Color_3, Color_4) then "checkColorPairs(4) = 4*3/2 = 6 unique pairs. For each of the 6 pairs the console would print something similar to the following below (so long as the visionMode = 4).

Pure_White_BG (#FFFFFF) vs Dark_Text (#1A1A1A) - Contrast: 17.40:1 - Good color separation
  Protanopia separation score: 1.55
  Deuteranopia separation score: 1.56
  Tritanopia separation score: 1.55

It's also at this time the console would print the number of evaluated unique pair(s), Lowest contrast: (X.Y) : 1, and Number of "flagged/risky pair(s) with warnings: (X). The number of "riskyPairs" is determined by several mathmatical comparisons that are checking for a variety of issues via "calculateColorDifference" and "computeContrastRatio" (found in ColorCollection.cpp).

When the user is ready to save the report (option 5) they can do so by naming a folder and file (if using browser.cpp) and so long as the report is not empty the file will save.

Selecting option 6 will exit the program AND the saved file will remain saved after the program closes.

Within the saved report there are "web tips" that are generated based on the specific warning a color pairing produces. These "web tips" are only shown in the report because 1) a color pairing can produce multiple warnings, which then can produce multiple "web tips", and then the console becomes cumbersome and difficult to read.

---Comments from the developer---
It was frustrating at first to decide how I could let the user input information but, once I researched how I can use a feature like "trimWhiteSpace(str)" that strips away the leading and trailing spaces from color strings, roles, and filenames and "readIntInRange(prompt, minVal, maxVal)" which keeps the menu and vision-mode choices in the bounds of 1-6 and 1-4, isValidChannel(value) forces the only 0-255 range for RGB values and other numbers never enter a "Color" struct, parseHexColor(token, r, g, b) takes out the leading # and cthen checks each character with isxdigit, parseRgbColor(line, r, g, b) turns commas into spaces and reads exactly three int's from a stringstream and then checks the 0-255 range, ColorCollection::addColor combines hex and RGB parasing and rejects duplicate r,g,b triples and only pushes new "Color"s into the vector to avoid checking redundant color pairs.

All of that data validation and "bulletproofing" was actually my biggest challenge because it had nothing to do with "what is my program doing" but plays a major impact in "does my program do what it's meant to do" and ultimately I want to show I can make a program that does something. I think the value of this program is that it could be scaled up do to more and may save someone else time who would want to take it further. I certainly learned a lot from this project, it was a bit gut wrenching to have to start over but I suppose it's something that had to be done if you want a different outcome. Something I'm disappointed in is that I wasn't able to implement better math or color comparison techniques that would serve a greater robust user base...although this is essentially a poor man's version of better software...but I like that I could give detailed instructions to the user and hopefully their expectations of the outcomes matched what the actual outcome was of the program.

Thank you for reading and trying this program if you did!
## Developer

John King
CSCI 111

```

Here is an example of the V3.0 program running:

```
----- Website Color Checker: begin -----

Welcome to the Website Color Checker! Here you can enter colors by using hexcode or RGB values
and check across 3 different color blindness types to see if the colors you're using are creating
potential issues for some users with the most common forms of color blindness.
This program is meant to handle a small number of colors and is not suited for scientific work.
The best current use case is to quickly check color distances and contrasts in a very simple way.
1. Add a color (Hex or RGB)
2. Load 8 test sample colors
3. Specify the color blindness type (do not change to check for all types)
4. Check color pairs for color seperation scores and flags or warnings (tips on these are provided in the saved report)
5. Create a save file for this session.
6. Exit to finalize and access your save for this session.
Select an option (1-6): 2
Loaded 8 sample colors (total: 8).

1. Add a color (Hex or RGB)
2. Load 8 test sample colors
3. Specify the color blindness type (do not change to check for all types)
4. Check color pairs for color seperation scores and flags or warnings (tips on these are provided in the saved report)
5. Create a save file for this session.
6. Exit to finalize and access your save for this session.
Select an option (1-6): 2

--- Color Pair Check (All Deficiency Modes + Standard Contrast) ---
(colors pairs and data are displayed)

Summary: Evaluated 28 unique pair(s). Lowest contrast: 1.01:1. Number of flagged/risky pair(s) with warnings: 15.

1. Add a color (Hex or RGB)
2. Load 8 test sample colors
3. Specify the color blindness type (do not change to check for all types)
4. Check color pairs for color seperation scores and flags or warnings (tips on these are provided in the saved report)
5. Create a save file for this session.
6. Exit to finalize and access your save for this session.
Select an option (1-6): 5
Enter a file folder name AND an file (ex:, Reports/ColorCheckReport1.txt) (Using a file name already in use will replace it with the new file with the same name.): test/filetest.txt

1. Add a color (Hex or RGB)
2. Load 8 test sample colors
3. Specify the color blindness type (do not change to check for all types)
4. Check color pairs for color seperation scores and flags or warnings (tips on these are provided in the saved report)
5. Create a save file for this session.
6. Exit to finalize and access your save for this session.
Select an option (1-6): 6
Exiting program, any saved folders and files should now be generated.

Example report file using the 8 test samples
Color Vision Report
Mode: All Deficiency Modes + Standard Contrast
Colors: 8

Pure_White_BG (#FFFFFF) vs Dark_Text (#1A1A1A) - Contrast: 17.40:1 - Good color separation
  Protanopia separation score: 1.55
  Deuteranopia separation score: 1.56
  Tritanopia separation score: 1.55
Pure_White_BG (#FFFFFF) vs Alert_Red (#FF0000) - Contrast: 4.00:1 - Good color separation
  Protanopia separation score: 1.18
  Deuteranopia separation score: 1.11
  Tritanopia separation score: 1.41
Pure_White_BG (#FFFFFF) vs Greedy_Green (#00FF00) - Contrast: 1.37:1 - Low color separation
  Protanopia separation score: 1.10
  Deuteranopia separation score: 1.17
  Tritanopia separation score: 1.23
  Web tip: Very low contrast (< 1.5:1) means nearly identical brightness; these colors can blend in grayscale or glare.
Pure_White_BG (#FFFFFF) vs Bold_Blue (#0000FF) - Contrast: 8.59:1 - Good color separation
  Protanopia separation score: 1.43
  Deuteranopia separation score: 1.45
  Tritanopia separation score: 1.19
Pure_White_BG (#FFFFFF) vs HighViz_Yellow (#FFFF00) - Contrast: 1.07:1 - Low color separation
  Protanopia separation score: 0.76
  Deuteranopia separation score: 0.70
  Tritanopia separation score: 0.77
  Web tip: Very low contrast (< 1.5:1) means nearly identical brightness; these colors can blend in grayscale or glare.
Pure_White_BG (#FFFFFF) vs Muted_Gray (#808080) - Contrast: 3.95:1 - Good color separation
  Protanopia separation score: 0.86
  Deuteranopia separation score: 0.86
  Tritanopia separation score: 0.86
Pure_White_BG (#FFFFFF) vs Magenta (#FF00FF) - Contrast: 3.14:1 - Good color separation
  Protanopia separation score: 0.66
  Deuteranopia separation score: 0.57
  Tritanopia separation score: 0.65
Dark_Text (#1A1A1A) vs Alert_Red (#FF0000) - Contrast: 4.35:1 - Good color separation
  Protanopia separation score: 0.66
  Deuteranopia separation score: 0.80
  Tritanopia separation score: 0.86
Dark_Text (#1A1A1A) vs Greedy_Green (#00FF00) - Contrast: 12.68:1 - Good color separation
  Protanopia separation score: 0.49
  Deuteranopia separation score: 0.39
  Tritanopia separation score: 0.50
Dark_Text (#1A1A1A) vs Bold_Blue (#0000FF) - Contrast: 2.03:1 - Low color separation
  Protanopia separation score: 0.67
  Deuteranopia separation score: 0.61
  Tritanopia separation score: 0.63
Dark_Text (#1A1A1A) vs HighViz_Yellow (#FFFF00) - Contrast: 16.21:1 - Good color separation
  Protanopia separation score: 1.27
  Deuteranopia separation score: 1.29
  Tritanopia separation score: 1.03
Dark_Text (#1A1A1A) vs Muted_Gray (#808080) - Contrast: 4.41:1 - Good color separation
  Protanopia separation score: 0.69
  Deuteranopia separation score: 0.69
  Tritanopia separation score: 0.69
Dark_Text (#1A1A1A) vs Magenta (#FF00FF) - Contrast: 5.55:1 - Good color separation
  Protanopia separation score: 0.92
  Deuteranopia separation score: 0.99
  Tritanopia separation score: 1.05
Alert_Red (#FF0000) vs Greedy_Green (#00FF00) - Contrast: 2.91:1 - Low color separation
  Protanopia separation score: 0.30
  Deuteranopia separation score: 0.56
  Tritanopia separation score: 1.11
Alert_Red (#FF0000) vs Bold_Blue (#0000FF) - Contrast: 2.15:1 - Low color separation
  Protanopia separation score: 1.10
  Deuteranopia separation score: 1.17
  Tritanopia separation score: 1.22
Alert_Red (#FF0000) vs HighViz_Yellow (#FFFF00) - Contrast: 3.72:1 - Good color separation
  Protanopia separation score: 0.66
  Deuteranopia separation score: 0.57
  Tritanopia separation score: 0.64
Alert_Red (#FF0000) vs Muted_Gray (#808080) - Contrast: 1.01:1 - Low color separation
  Protanopia separation score: 0.51
  Deuteranopia separation score: 0.55
  Tritanopia separation score: 0.84
  Web tip: Very low contrast (< 1.5:1) means nearly identical brightness; these colors can blend in grayscale or glare.
Alert_Red (#FF0000) vs Magenta (#FF00FF) - Contrast: 1.27:1 - Low color separation
  Protanopia separation score: 0.76
  Deuteranopia separation score: 0.70
  Tritanopia separation score: 0.77
  Web tip: Very low contrast (< 1.5:1) means nearly identical brightness; these colors can blend in grayscale or glare.
Greedy_Green (#00FF00) vs Bold_Blue (#0000FF) - Contrast: 6.26:1 - Good color separation
  Protanopia separation score: 0.80
  Deuteranopia separation score: 0.62
  Tritanopia separation score: 0.15
  Web tip: Tritanopia separation is low; increase brightness difference or add clear outlines.
Greedy_Green (#00FF00) vs HighViz_Yellow (#FFFF00) - Contrast: 1.28:1 - Low color separation
  Protanopia separation score: 0.80
  Deuteranopia separation score: 0.94
  Tritanopia separation score: 0.95
  Web tip: Very low contrast (< 1.5:1) means nearly identical brightness; these colors can blend in grayscale or glare.
Greedy_Green (#00FF00) vs Muted_Gray (#808080) - Contrast: 2.88:1 - Low color separation
  Protanopia separation score: 0.28
  Deuteranopia separation score: 0.32
  Tritanopia separation score: 0.46
Greedy_Green (#00FF00) vs Magenta (#FF00FF) - Contrast: 2.29:1 - Low color separation
  Protanopia separation score: 0.55
  Deuteranopia separation score: 0.62
  Tritanopia separation score: 0.91
Bold_Blue (#0000FF) vs HighViz_Yellow (#FFFF00) - Contrast: 8.00:1 - Good color separation
  Protanopia separation score: 1.50
  Deuteranopia separation score: 1.47
  Tritanopia separation score: 1.01
Bold_Blue (#0000FF) vs Muted_Gray (#808080) - Contrast: 2.18:1 - Low color separation
  Protanopia separation score: 0.75
  Deuteranopia separation score: 0.74
  Tritanopia separation score: 0.51
Bold_Blue (#0000FF) vs Magenta (#FF00FF) - Contrast: 2.74:1 - Low color separation
  Protanopia separation score: 0.79
  Deuteranopia separation score: 0.94
  Tritanopia separation score: 0.95
HighViz_Yellow (#FFFF00) vs Muted_Gray (#808080) - Contrast: 3.68:1 - Good color separation
  Protanopia separation score: 0.75
  Deuteranopia separation score: 0.73
  Tritanopia separation score: 0.50
HighViz_Yellow (#FFFF00) vs Magenta (#FF00FF) - Contrast: 2.92:1 - Low color separation
  Protanopia separation score: 0.81
  Deuteranopia separation score: 0.63
  Tritanopia separation score: 0.15
Muted_Gray (#808080) vs Magenta (#FF00FF) - Contrast: 1.26:1 - Low color separation
  Protanopia separation score: 0.27
  Deuteranopia separation score: 0.30
  Tritanopia separation score: 0.45
  Web tip: Very low contrast (< 1.5:1) means nearly identical brightness; these colors can blend in grayscale or glare.
