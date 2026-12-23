#include "InputHelper.h"

bool textToNumber(string text, int& number)
{
    if (text.length() == 0 || text.length() > 9)   // 9 digits so it fits in an int
        return false;

    int result = 0;
    for (int i = 0; i < (int)text.length(); i++)
    {
        if (text[i] < '0' || text[i] > '9')
            return false;
        result = result * 10 + (text[i] - '0');
    }
    number = result;
    return true;
}

bool isValidText(string text)
{
    bool hasVisibleCharacter = false;
    for (int i = 0; i < (int)text.length(); i++)
    {
        if (text[i] == '|')
            return false;
        if (text[i] != ' ')
            hasVisibleCharacter = true;
    }
    return hasVisibleCharacter;
}

int splitLine(string line, string parts[], int maxParts)
{
    int partCount = 0;
    string currentPart = "";

    for (int i = 0; i < (int)line.length(); i++)
    {
        if (line[i] == '\r')
            continue;
        if (line[i] == '|')
        {
            if (partCount < maxParts)
                parts[partCount] = currentPart;
            partCount++;
            currentPart = "";
        }
        else
        {
            currentPart += line[i];
        }
    }
    if (partCount < maxParts)
        parts[partCount] = currentPart;
    partCount++;

    if (partCount > maxParts)
        partCount = maxParts;
    return partCount;
}
