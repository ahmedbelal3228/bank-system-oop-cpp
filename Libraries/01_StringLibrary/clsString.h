#pragma once

#include <string>
#include <vector>

class clsString
{

private:
    std::string _Value;

public:
    // Deconstructor
    clsString();
    clsString(std::string value);

    // getter and setter
    void setValue(const std::string &value);
    std::string getValue() const;

    // String Util Methods
    // ====================================================================================================
    // ________________________________________________________________________________________
    // * Counts the number of words in the input string separated by the given delimiter.
    static int countWords(const std::string &s, const std::string &delimiter);
    int countWords(const std::string &delimiter) const;
    int countWords() const;
    // ________________________________________________________________________________________
    static void splitStringToWords_1(std::string s, const char &delim, std::vector<std::string> &vWords);
    void splitStringToWords_1(const char &delim, std::vector<std::string> &vWords);
    void splitStringToWords_1(std::vector<std::string> &vWords);
    // ________________________________________________________________________________________

    // ________________________________________________________________________________________
    static std::vector<std::string> splitString(std::string s, const std::string &delim);
    std::vector<std::string> splitString(const std::string &delim);
    std::vector<std::string> splitString();
    // ________________________________________________________________________________________

    // ________________________________________________________________________________________
    static void printStringVector(std::vector<std::string> &v);
    // ________________________________________________________________________________________
    static void trimString(std::string &s);
    void trimString();
    // ________________________________________________________________________________________
    static void convertStringToLower(std::string &s);
    void convertStringToLower();
    // ________________________________________________________________________________________
    static std::string convertStringToUpper(const std::string &s);
    std::string convertStringToUpper();
    // ________________________________________________________________________________________
    static std::string replaceWord(const std::string &inputString, const std::string &targetWord, const std::string &replacementWord, bool matchCase = false);
    std::string replaceWord(const std::string &targetWord, const std::string &replacementWord, bool matchCase = false);

    // ________________________________________________________________________________________
};
