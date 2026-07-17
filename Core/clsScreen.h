#pragma once
#include <iostream>
#include "clsUser.h"
#include "global.h"
#include "clsDate.h"
using namespace std;

class clsScreen
{
protected:
    struct sDate
    {
        int year;
        short month;
        short day;
    };

    static void _printCurrentUserInfo()
    {
        cout << "Username: " << currentUser.fullName() << " .\n";
    }
    // ____________________________________________
    static void _DrawScreenHeader(const string &title, const string &subTitle = "")
    {
        // clsDate constructor -> returns an ojbect holds the current date
        clsDate currentDate;

        cout << "========================================\n";
        cout << "            " << title << "\n";

        if (!subTitle.empty())
            cout << "            " << subTitle << "\n";

        cout << "----------------------------------------\n";
        cout << "User     : " << currentUser.fullName() << "\n";
        cout << "Date     : " << currentDate.dateToString() << "\n";
        cout << "========================================\n\n";
    }

    // ____________________________________________
    static void _clearScreen()
    {
#ifdef _WIN32
        system("cls");
#else
        system("clear");
#endif
    }

    static bool checkAccessRights(clsUser::enPermissions permission)
    {
        // Allow access when the current user has the required permission.
        if (currentUser.checkAccessPermission(permission))
            return true;

        // Otherwise, show an access-denied screen.
        _clearScreen();
        _DrawScreenHeader("ACCESS DENIED");
        cout << "You do not have permission to access this screen.\n";

        // Tell the caller that access was denied.
        return false;
    }

    // ____________________________________________
};
