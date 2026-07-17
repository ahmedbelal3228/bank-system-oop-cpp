#pragma once
#include <iostream>
#include <string>
#include "clsScreen.h"
#include "clsBankClient.h"
#include "clsInputValidation.h"

class clsFindClientScreen : protected clsScreen
{

private:
    // ____________________________________________
    static void _printClient(const clsBankClient &client)
    {
        cout << "\nClient Card:";
        cout << "\n___________________";
        cout << "\nFirstName   : " << client.getFirstName();
        cout << "\nLastName    : " << client.getLastName();
        cout << "\nFull Name   : " << client.fullName();
        cout << "\nEmail       : " << client.getEmail();
        cout << "\nPhone       : " << client.getPhone();
        cout << "\naccountNumber : " << client.getAccountNumber();
        cout << "\nBalance     : " << client.getAccountBalance();
        cout << "\n___________________\n";
    }

    static void _findClient()
    {
        // Stop this screen if the current user does not have permission.
        if (!checkAccessRights(clsUser::pFindClient))
            return;

        string accountNumber = clsInputValidation::readString("Enter Account Number: ");
        while (!clsBankClient::isClientExist(accountNumber))
        {
            cout << "\n-No client with this accountNumber !\n";
            cout << "-Please try again!\n";
            accountNumber = clsInputValidation::readString("\nEnter the accountNumber: ");
        }

        clsBankClient client = clsBankClient::find(accountNumber);

        if (!client.isEmpty())
        {
            _printClient(client);
        }
    }

    // ------------------------
public:
    static void findClientScreen()
    {
        _DrawScreenHeader("FIND CLIENT.");
        _findClient();
    }
};
