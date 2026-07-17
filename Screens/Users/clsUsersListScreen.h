#pragma once
#include <iostream>
#include <iomanip>
#include <string>
#include "clsScreen.h"
#include "clsUser.h"
#include "clsInputValidation.h"
using namespace std;

class clsUsersListScreen : protected clsScreen

{

private:
    // ____________________________________________
    static void _displayUserRecord(clsUser user, int n)
    {
        cout << "| " << left << setw(5) << n
             << "| " << left << setw(14) << user.getUserName()
             << "| " << left << setw(24) << user.fullName()
             << "| " << left << setw(26) << user.getEmail()
             << "| " << left << setw(13) << user.getPhone()
             << "| " << right << setw(11) << user.getPermissions()
             << " |\n";
    }

    // ____________________________________________
    static void printHorizontalTableBorder()
    {
        cout << string(106, '-') << "\n";
    }

    // ____________________________________________
    static void _printTableHeader()
    {
        printHorizontalTableBorder();
        cout << "| " << left << setw(5) << "No."
             << "| " << left << setw(14) << "User Name"
             << "| " << left << setw(24) << "Full Name"
             << "| " << left << setw(26) << "Email"
             << "| " << left << setw(13) << "Phone"
             << "| " << right << setw(11) << "Permissions" << " |\n";
        printHorizontalTableBorder();
    }

    // ____________________________________________
    // Iterates through a list of users and prints each one as a table row.
    static void _showUsersList()
    {
        vector<clsUser> vUsers = clsUser::getUserList();
        int n = 1;

        cout << "\n\t\t\t\tUsers List (" << vUsers.size() << ") User(s).\n\n";

        _printTableHeader();
        if (vUsers.empty())
        {
            cout << "| " << left << setw(102) << "No users available in the system." << " |\n";
        }
        else
        {
            for (clsUser &user : vUsers)
            {
                _displayUserRecord(user, n++);
            }
        }
        printHorizontalTableBorder();
    }

public:
    static void showUserListScreen()
    {
        _DrawScreenHeader("Users List Screen.");
        _showUsersList();
    }
};