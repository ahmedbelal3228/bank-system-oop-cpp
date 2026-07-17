#pragma once
#include <iostream>
#include <iomanip>
#include <string>
#include "clsScreen.h"
#include "clsBankClient.h"
#include "clsUtilL.h"
class clsBalancesListScreen : protected clsScreen
{
private:
    // ____________________________________________
    static void _printHorizontalTableBorder()
    {
        cout << string(77, '-') << "\n";
    }

    // ____________________________________________
    static void _printBalancesTableHeader()
    {
        _printHorizontalTableBorder();
        cout << "| " << left << setw(5) << "No."
             << "| " << left << setw(17) << "Account Number"
             << "| " << left << setw(30) << "Client Name"
             << "| " << right << setw(15) << "Balance" << " |\n";
        _printHorizontalTableBorder();
    }

    // ____________________________________________
    static void _displayClientBalanceRecord(clsBankClient client, int n)
    {
        cout << "| " << left << setw(5) << n
             << "| " << left << setw(17) << client.getAccountNumber()
             << "| " << left << setw(30) << client.fullName()
             << "| " << right << setw(15) << fixed << setprecision(2) << client.getAccountBalance()
             << " |\n";
    }

    // ____________________________________________
    static void _showBalancesList()
    {
        vector<clsBankClient> vClients = clsBankClient::getClinetsList();
        int n = 1;
        cout << "\n\t\t\tBalances List (" << vClients.size() << ") Client(s).\n\n";
        _printBalancesTableHeader();
        if (vClients.size() == 0)
        {
            cout << "| " << left << setw(73) << "No clients available in the system." << " |\n";
        }
        else
        {
            // print clients inside the table
            for (clsBankClient &client : vClients)
            {
                _displayClientBalanceRecord(client, n);
                n++;
            }
        }
        _printHorizontalTableBorder();

        double totalBalance = clsBankClient::calcTotalBalance();
        cout << "\nTotal Balances : " << fixed << setprecision(2) << totalBalance << endl;
        cout << "In Words       : " << clsUtil::num2Words(totalBalance) << endl;
    }

public:
    // ____________________________________________
    static void balancesListScreen()
    {
        _DrawScreenHeader("BALANCES SCREEN.");
        _showBalancesList();
    }
};