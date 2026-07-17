#pragma once
#include <iostream>
#include <iomanip>
#include <string>
#include "clsScreen.h"
#include "clsBankClient.h"
using namespace std;

class clsClientsListScreen : protected clsScreen
{

private:
    // ____________________________________________
    static void printHorizontalTableBorder()
    {
        cout << string(120, '-') << "\n"; // full-width border matching table
    }

    // ____________________________________________
    static void _printTableHeader()
    {
        printHorizontalTableBorder();
        cout << "| " << left << setw(5) << "Num"
             << "| " << left << setw(15) << "Account Number"
             << "| " << left << setw(10) << "Pin Code"
             << "| " << left << setw(25) << "Client Name"
             << "| " << left << setw(25) << "Email"
             << "| " << left << setw(12) << "Phone"
             << "| " << left << setw(12) << "Balance" << "|\n";
        printHorizontalTableBorder();
    }

    // ____________________________________________
    static void _displayClientRecord(clsBankClient client, int n)
    {
        cout << "| " << setw(5) << left << n
             << "| " << setw(15) << left << client.getAccountNumber()
             << "| " << setw(10) << left << client.getPinCode()
             << "| " << setw(25) << left << client.fullName()
             << "| " << setw(25) << left << client.getEmail()
             << "| " << setw(12) << left << client.getPhone()
             << "| " << setw(12) << left << fixed << setprecision(3) << client.getAccountBalance()
             << "|\n"; // end row
    }

    // ____________________________________________
    // Iterates through a list of clients and prints each one using displayClientCard
    static void _showClientsList()
{
        // Stop this screen if the current user does not have permission.
        if (!checkAccessRights(clsUser::pListClients))
            return;

        vector<clsBankClient> vClients = clsBankClient::getClinetsList();
        int n = 1;

        cout << "\n\t\t\t\t\t      Client List (" << vClients.size() << ") Client(s).\n";

        _printTableHeader();
        if (vClients.empty())
        {
            cout << "| " << setw(138) << left << "No Clients Available In the System!" << "|\n";
        }
        else
        {
            for (clsBankClient &client : vClients)
             {
                _displayClientRecord(client, n++);
            }
        }
        printHorizontalTableBorder();
    }

public:
    static void showClientListScreen()
    {
        _DrawScreenHeader("Clients List Screen.");
        _showClientsList();
    }
};
