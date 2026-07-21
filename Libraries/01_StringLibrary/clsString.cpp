#include "clsString.h"
#include <iostream>
// Constructor
clsString::clsString() { _Value = ""; }
clsString::clsString(std::string value) { _Value = value; }

// getter and setter
void clsString::setValue(const std::string &value) { _Value = value; }

std::string clsString::getValue() const { return _Value; }

// String Util Methods
// ====================================================================================================

// ________________________________________________________________________________________

void clsString::convertStringToLower(std::string &s)
{

    for (char &c : s)
        c = tolower(c);
}

void clsString::convertStringToLower()
{
    convertStringToLower(_Value);
}

// ________________________________________________________________________________________
std::string clsString::convertStringToUpper(const std::string &s)
{
    std::string newString = s;
    for (char &c : newString)
    {
        c = toupper(c);
    }
    return newString;
}

std::string clsString::convertStringToUpper()
{
    return convertStringToUpper(_Value);
}

// ________________________________________________________________________________________

// ________________________________________________________________________________________
// * Counts the number of words in the input string separated by the given delimiter.
int clsString::countWords(const std::string &inputString, const std::string &delimiter)
{

    /*
     * The function works by repeatedly finding the delimiter, extracting the substring before it,
     * counting it if it's not empty, and then removing that part from the string.
     * Finally, it checks for any remaining substring after the last delimiter and counts it too.
     */

    // make a copy of the string to make it intact
    std::string s = inputString;
    std::size_t pos = 0;  // Position of the delimiter in the string
    std::string tempWord; // Temporary string to hold the current word
    int wordsCount = 0;   // Counter for words found

    // Loop until no delimiter is found in the string
    while ((pos = s.find(delimiter)) != std::string::npos)
    {
        // Extract substring from start up to the delimiter position
        tempWord = s.substr(0, pos);

        // Count the substring as a word only if it is not empty
        if (tempWord != "")
            wordsCount++;

        // Remove the processed word and delimiter from the string
        s.erase(0, pos + delimiter.length());
    }

    // After the loop, check if any remaining substring exists and count it as a word
    if (s != "")
        wordsCount++;

    return wordsCount; // Return the total number of words counted
}

int clsString::countWords(const std::string &delimiter) const { return countWords(_Value, delimiter); }
int clsString::countWords() const { return countWords(_Value, " "); }
// ________________________________________________________________________________________

// ________________________________________________________________________________________
/*
 * Splits the input string into words separated by spaces.
 * Handles the last word without trailing space.
 */
void clsString::splitStringToWords_1(std::string s, const char &delim, std::vector<std::string> &vWords)
{
    std::string tempWord = "";

    for (short i = 0; i < s.length(); ++i)
    {
        if (s[i] != delim)
            tempWord += s[i];
        else if (!tempWord.empty())
        {
            vWords.push_back(tempWord);
            tempWord = "";
        }
    }
    // After the loop, tempWord may hold the last word if the string doesn't end with a space.
    // Check if tempWord is not empty, then add it to the vector to include the final word.
    if (!tempWord.empty())
        vWords.push_back(tempWord);
}

void clsString::splitStringToWords_1(const char &delim, std::vector<std::string> &vWords)
{
    splitStringToWords_1(_Value, delim, vWords);
}

void clsString::splitStringToWords_1(std::vector<std::string> &vWords)
{
    splitStringToWords_1(_Value, ' ', vWords);
}
// ________________________________________________________________________________________

// ________________________________________________________________________________________
std::vector<std::string> clsString::splitString(std::string s, const std::string &delim)
{

    std::vector<std::string> vWords;
    short pos = 0;        // Position of the delimiter in the string
    std::string tempWord; // Temporary string to hold the current word

    // Loop as long as the delimiter is found in the string
    while ((pos = s.find(delim)) != std::string::npos)
    {
        // Extract the substring from the start up to the delimiter position
        tempWord = s.substr(0, pos);

        // Add the substring to the vector only if it is not empty
        if (tempWord != "")
            vWords.push_back(tempWord);

        // Remove the extracted word and the delimiter from the original string
        s.erase(0, pos + delim.length());
    }

    // After the loop ends, add any remaining part of the string as the last word if not empty
    if (s != "")
        vWords.push_back(s);

    return vWords;
}

std::vector<std::string> clsString::splitString(const std::string &delim)
{
    return splitString(_Value, delim);
}

std::vector<std::string> clsString::splitString()
{
    return splitString(_Value, " ");
}

// ________________________________________________________________________________________

void clsString::printStringVector(std::vector<std::string> &v)
{
    std::vector<std::string>::iterator first = v.begin();
    std::vector<std::string>::iterator last = v.end();

    for (auto it = first; it != last; ++it)
    {
        std::cout << *it;
        if (next(it) != v.end())
            std::cout << " - ";
    }
    std::cout << std::endl;
}
// ________________________________________________________________________________________

// ________________________________________________________________________________________
void clsString::trimString(std::string &s)
{
    size_t firstNonSpaceChar = s.find_first_not_of(' ');
    if (firstNonSpaceChar == std::string::npos)
        s = "";
    size_t lastNonSpaceChar = s.find_last_not_of(' ');
    int nonSpaceSize = lastNonSpaceChar - firstNonSpaceChar;
    s = s.substr(firstNonSpaceChar, nonSpaceSize + 1);
}

void clsString::trimString()
{
    trimString(_Value);
}
// ________________________________________________________________________________________

// ________________________________________________________________________________________
std::string clsString::replaceWord(const std::string &inputString, const std::string &targetWord, const std::string &replacementWord, bool matchCase)
{

    // Prevent infinite loop if targetWord is empty
    if (targetWord.empty())
    {
        std::cout << "Error: Target word cannot be empty." << std::endl;
        return inputString;
    }

    size_t pos = 0;
    std::string sOriginal = inputString; // this what we will work on
    std::string sSearch = inputString;   // copy for searching
    std::string loweredTarget = targetWord;

    if (!matchCase)
    {
        // lowercase copy of the input just for searching
        convertStringToLower(sSearch);
        // lowercase copy of the targetWord (for searching)
        convertStringToLower(loweredTarget);
    }
    while ((pos = sSearch.find(loweredTarget, pos)) != std::string::npos)
    {
        sOriginal.replace(pos, targetWord.length(), replacementWord);

        // Also update the lowercase search version, to keep lengths equal
        sSearch.replace(pos, targetWord.length(), replacementWord);
        pos += replacementWord.length();
    }
    if (inputString == sOriginal)
        std::cout << "Target word not found!, No replacement made\n";

    return sOriginal;
};

std::string clsString::replaceWord(const std::string &targetWord, const std::string &replacementWord, bool matchCase)
{
    return replaceWord(_Value, targetWord, replacementWord, matchCase);
}
// ________________________________________________________________________________________
