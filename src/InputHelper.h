#ifndef INPUT_HELPER_H
#define INPUT_HELPER_H

#include <string>
using namespace std;

// Converts text like "25" into the number 25.
// Returns false if the text is empty or not a whole positive number. O(k), k = text length
bool textToNumber(string text, int& number);

// Returns true if text has at least one visible character and no '|'
// (we use '|' to separate fields in our files). O(k)
bool isValidText(string text);

// Splits a line like "1|Ali|25" into parts {"1","Ali","25"}.
// Returns how many parts were found. Ignores '\r' (Windows line endings). O(k)
int splitLine(string line, string parts[], int maxParts);

#endif
