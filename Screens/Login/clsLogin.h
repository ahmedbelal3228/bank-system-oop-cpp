#pragma once
#include <iostream>
#include <fstream>
#include "clsUser.h"
#include "clsScreen.h"
#include "clsInputValidation.h"
#include "global.h"
#include "clsMainScreen.h"
#include "clsLoginRegister.h"
// constant value
class clsLogin : protected clsScreen
{
private:
    static bool _authenticateUser(string &username, string &password)
    {
        currentUser = clsUser::find(username, password);
        return !currentUser.isEmpty();
    }

    static bool _login()
    {

        const short maximumAttempts = 3;
        short failedAttempts = 0;
        int remainingAttempts = maximumAttempts;
        while (failedAttempts < maximumAttempts)
        {

            string username = clsInputValidation::readString("Enter username: ");
            string password = clsInputValidation::readString("Enter password: ");

            if (_authenticateUser(username, password))
            {
                clsLoginRegister::addLoginRegister();
                clsMainScreen::launchMainMenu();
                return true;
            }
            ++failedAttempts;
            remainingAttempts = maximumAttempts - failedAttempts;
            cout
                << "\nInvalid username/password!\n";
            cout << "You have " << remainingAttempts << " attempt(s) left.\n\n";
        }
        // the while loop end (meaning that that failed attempts reached the maximum)
        cout << "\nYour are Locked after " << maximumAttempts << " failed attempts \n\n";
        return false;
    }

public:
    static bool loginScreen()
    {
        _clearScreen();
        _DrawScreenHeader("LOGIN SCREEN");
        return _login();
    }
};