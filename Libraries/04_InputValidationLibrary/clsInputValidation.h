#pragma once
#include <iostream>
#include <string>

class clsInputValidation
{
public:
    // ____________________________________________
    // Removes leading and trailing spaces from a string
    static string trimString(string s)
    {
        size_t firstNonSpace = s.find_first_not_of(' ');
        if (firstNonSpace == string::npos)
            return ""; // Return empty string if all spaces

        size_t lastNonSpace = s.find_last_not_of(' ');
        // Return the substring without leading/trailing spaces
        return s.substr(firstNonSpace, lastNonSpace - firstNonSpace + 1);
    }

    // ____________________________________________
    // Reads a full line string from standard input
    static std::string readString(std::string message = "Please enter a string: ")
    {
        std::string s;
        while (true)
        {
            std::cout << message;
            getline(std::cin >> std::ws, s);
            s = trimString(s);
            // reject empty input
            if (s.empty())
            {
                std::cout << "Input cannot be empty, try again!\n";
                continue;
            }
            return s;
        }
        return s;
    }

    // ____________________________________________
    static float readFloatNumber(
        string message = "Please enter a float number: ",
        string errorMessage = "Invalid number, try again!\n")
    {
        float number;
        while (true)
        {
            cout << message;

            if (cin >> number)
            {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                return number;
            }

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << errorMessage;
        }
    }

    // ____________________________________________
    static double readDoubleNumber(
        string message = "Please enter a double number: ",
        string errorMessage = "Invalid number, try again!\n")
    {
        double number;
        while (true)
        {
            cout << message;

            if (cin >> number)
            {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                return number;
            }

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << errorMessage;
        }
    }

    // ____________________________________________
    static int readIntNumber(
        string message = "Please enter an integer number: ",
        string errorMessage = "Invalid number, try again!\n")
    {
        int number;
        while (true)
        {
            cout << message;

            if (cin >> number)
            {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                return number;
            }

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << errorMessage;
        }
    }

    // ____________________________________________
    static short readShortNumBetween(string message = "Please enter a number: ", int start = 0, int end = 32767)
    {
        short num;
        string errorMessage = "\nInvalid Input..! ";
        while (true)
        {
            cout << message;
            if (cin >> num)
            {
                if (num >= start && num <= end)
                {
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    return num;
                }

                cout << "Please enter a number between " << start << " and " << end << ".\n";
            }
            if (cin.fail())
            {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << errorMessage << endl;
            }
        }
    }

    // ____________________________________________
    static string sToLower(string s)
    {
        for (char &c : s)
        {
            if (isupper(c))
                c = tolower(c);
        }

        return s;
    }

    // ____________________________________________
    // Asks the user a yes/no confirmation question.
    // Returns true if the answer starts with 'y' or 'Y'; otherwise returns false.
    static bool isSure(string message = "Are you sure?: ")
    {

        cout << message << endl;
        string answer;
        getline(cin, answer);
        string lowerAnswer = sToLower(answer);
        if (!lowerAnswer.empty() && lowerAnswer[0] == 'y')
            return true;

        else
            return false;
    }
}

;