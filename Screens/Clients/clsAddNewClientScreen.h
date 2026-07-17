#pragma once
#include <iostream>
#include <string>
#include "clsScreen.h"
#include "clsBankClient.h"
#include "clsInputValidation.h"
#include "clsUser.h"

using namespace std;

class clsAddNewClientScreen : protected clsScreen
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

    // -------------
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
    static void _addNewClient()
    {

        // Stop this screen if the current user does not have permission.
        if (!checkAccessRights(clsUser::pAddNewClient))
            return;

        // Step 1: Ask the user for an account number
        // This will be the unique identifier for the client
        string accountNumber = clsInputValidation::readString("Enter account number: ");

        // Step 2: Ensure the account number is  unique
        // Keep asking until the user enters a non-existing account number
        while (clsBankClient::isClientExist(accountNumber))
        {
            cout << "Account number already exists. Please enter a different one.\n";
            accountNumber = clsInputValidation::readString("Enter account number: ");
        }

        // Step 3: Create a new client object with this account number
        // The object is created in AddNew mode (not yet saved to file)
        clsBankClient newClient = clsBankClient::GetAddNewClientOjbect(accountNumber);

        // Step 4: Read the rest of the client information from the user
        cout << "\nEnter client information:\n";
        _readClientInfo(newClient);

        // Step 5: Save the client (the class decides whether to add or fail based on its mode)
        clsBankClient::enSaveResult saveResult = newClient.save();

        // Step 6: Handle the result of the save operation
        switch (saveResult)
        {
        case clsBankClient::enSaveResult::saveSucceeded:
            cout << "___________________________________\n";
            cout << "Client added successfully.\n";
            _printClient(newClient);
            break;

        case clsBankClient::enSaveResult::failedAccountNumberExist:
            cout << "Error: Account number already exists.\n";
            break;

        case clsBankClient::enSaveResult::saveFailed:
            cout << "Error: Client could not be saved.\n";
            break;

        default:
            break;
        }
    }

public:
    static void addNewClientScreen()
    {
        _DrawScreenHeader("Add New Client Screen.");
        _addNewClient();
    }
};