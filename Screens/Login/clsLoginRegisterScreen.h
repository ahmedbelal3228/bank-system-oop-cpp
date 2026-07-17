#pragma once
#include <iostream>
#include <iomanip>
#include <string>
#include "clsScreen.h"
#include "clsLoginRegister.h"
using namespace std;

class clsLoginRegisterScreen : protected clsScreen
{
private:
    static void _printHorizontalTableBorder()
    {
        cout << string(94, '-') << "\n";
    }

    static void _printTableHeader()
    {
        _printHorizontalTableBorder();

        cout << "| " << left << setw(5) << "Num"
             << "| " << left << setw(12) << "Date"
             << "| " << left << setw(10) << "Time"
             << "| " << left << setw(20) << "Username"
             << "| " << left << setw(20) << "Password"
             << "| " << left << setw(15) << "Permissions"
             << "|\n";

        _printHorizontalTableBorder();
    }

    static void _displayLoginRegisterRecord(
        const clsLoginRegister &loginRegister,
        int number)
    {
        cout << "| " << left << setw(5) << number
             << "| " << left << setw(12) << loginRegister.getDate()
             << "| " << left << setw(10) << loginRegister.getTime()
             << "| " << left << setw(20) << loginRegister.getUsername()
             << "| " << left << setw(20) << loginRegister.getPassword()
             << "| " << left << setw(15) << loginRegister.getPermissions()
             << "|\n";
    }

    static void _showLoginRegister()
    {

        if (!checkAccessRights(clsUser::enPermissions::pShowLoginRegisters))
        {
            return;
        }
        vector<clsLoginRegister> loginRegisters =
            clsLoginRegister::getLoginRegisters();

        cout << "\n\t\t\tLogin Register List ("
             << loginRegisters.size()
             << ") Record(s).\n";

        _printTableHeader();

        if (loginRegisters.empty())
        {
            cout << "| " << left << setw(90)
                 << "No Login Records Available In the System!"
                 << "|\n";
        }
        else
        {
            int number = 1;

            for (const clsLoginRegister &loginRegister : loginRegisters)
            {
                _displayLoginRegisterRecord(loginRegister, number++);
            }
        }

        _printHorizontalTableBorder();
    }

public:
    static void showLoginRegisterScreen()
    {
        _DrawScreenHeader("LOGIN REGISTER SCREEN");
        _showLoginRegister();
    }
};