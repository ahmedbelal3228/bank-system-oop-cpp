#pragma once
#include <iostream>
#include <string>
#include "clsScreen.h"
#include "clsBankClient.h"
#include "clsInputValidation.h"

class clsUpdateClientScreen : protected clsScreen
{

private:
    // ____________________________________________
    static void _readClientInfo(clsBankClient &client)
    {

        client.setFirstName(clsInputValidation::readString("Enter First Name: "));

        client.setLastName(clsInputValidation::readString("Enter Last Name: "));

        client.setEmail(clsInputValidation::readString("Enter Email: "));
        client.setPhone(clsInputValidation::readString("Enter Phone: "));
        client.setPinCode(clsInputValidation::readString("Enter Pin Code: "));
        client.setAccountBalance(clsInputValidation::readFloatNumber("Enter Account Balance: "));
    }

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
        cout << "\nAccountnumber : " << client.getAccountNumber();
        cout << "\nBalance     : " << client.getAccountBalance();
        cout << "\n___________________\n";
    }

    // ____________________________________________
    static string _readExistingAccountNum(string message = "Enter the account number: ")
    {
        string accountNumber = clsInputValidation::readString(message);
        while (!clsBankClient::isClientExist(accountNumber))
        {
            cout << "\nNo client found with this account number.\n";
            cout << "Please try again.\n";
            accountNumber = clsInputValidation::readString(message);
        }
        return accountNumber;
    }

    // ____________________________________________
    static void _updateClient()
    {

        // Stop this screen if the current user does not have permission.
        if (!checkAccessRights(clsUser::pUpdateClients))
            return;

        // get the accountnumber from the user
        string accountNumber = _readExistingAccountNum("Enter the account number to deposit: ");

        // find the client with this accountnumber and assign it to a client object
        clsBankClient client = clsBankClient::find(accountNumber);

        // print the client info
        cout << "Client " << accountNumber << " info:\n";
        _printClient(client);

        // read the new date from the user
        cout << "\n\nUpdate Client Info:";
        cout << "\n____________________\n";
        _readClientInfo(client);

        // save the new client result
        clsBankClient::enSaveResult saveResult;
        saveResult = client.save();

        // check if the updated client has been saved or not and print a message of the result to the user ...
        // ***** note that, the result will be saved based on he is empty or updated
        switch (saveResult)
        {
        case clsBankClient::enSaveResult::saveFailed:
            cout << "\nError..!\nAccount was not saved because it's Empty";
            break;

        case clsBankClient::enSaveResult::saveSucceeded:
            cout << "\nAccount has been updated successfully :)\n";
            _printClient(client);
            break;

        case clsBankClient::enSaveResult::failedAccountNumberExist:
            cout << "Account number already exists.\n";
            break;
        }
    }

public:
    static void updateClientScreen()
    {
        _DrawScreenHeader("UPDATE CLIENT SCREEN.");
        _updateClient();
    }
};
