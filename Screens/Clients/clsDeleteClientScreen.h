#pragma once
#include <iostream>
#include <string>
#include "clsScreen.h"
#include "clsBankClient.h"
#include "clsInputValidation.h"

using namespace std;

class clsDeleteClientScreen : protected clsScreen
{

private:
    // ____________________________________________
    static void _printClient(clsBankClient client)
    {
        cout << "\nClient Card:";
        cout << "\n___________________";
        cout << "\nFirstName   : " << client.getFirstName();
        cout << "\nLastName    : " << client.getLastName();
        cout << "\nFull Name   : " << client.fullName();
        cout << "\nEmail       : " << client.getEmail();
        cout << "\nPhone       : " << client.getPhone();
        cout << "\nAccountnumber : " << client.getAccountNumber();
        cout << "\nBalance     : " << client.getAccountBalance();
        cout << "\n___________________\n";
    }

    // ____________________________________________
    static void _deleteClient()
    {

        // Stop this screen if the current user does not have permission.
        if (!checkAccessRights(clsUser::pDeleteClient))
            return;

        // take the account number
        string accountNumber;
        while (true)
        {

            accountNumber = clsInputValidation::readString("Enter account number: ");
            if (clsBankClient::isClientExist(accountNumber))
                break;
            cout << "\nAccount number [" << accountNumber << "] not found, try again.\n";
        }
        // find the client
        clsBankClient client = clsBankClient::find(accountNumber);
        client.print();
        bool sure = clsInputValidation::isSure("Are you sure you want to delete this client [" + accountNumber + "] ?");
        if (sure)
        {
            if (client.Delete())
            {
                cout << "\nClient Deleted Successfully :-)\n";

                _printClient(client);
            }
            else
                cout << "\nError Client Was not Deleted\n";
        }
    }

public:
    static void deleteClientScreen()
    {
        _DrawScreenHeader("Delete Client Screen.");
        _deleteClient();
    }
};
