#pragma once
#include <iostream>
#include <iomanip>
#include <string>
#include "clsScreen.h"
#include "clsBankClient.h"
#include "clsInputValidation.h"
#include "clsClientInputHelper.h"

class clsDepositScreen : protected clsScreen
{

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

    static string _readDepositAccountNumber()
    {

        return clsClientInputHelper::readExistingAccountNum("\nEnter account number to deposit: ");
    }

    // ____________________________________________
    static void _showDepositResult(clsBankClient::enTransactionResult enResult, const clsBankClient &client)
    {
        switch (enResult)
        {

        case clsBankClient::transactionSucceeded:
            cout << "\nDeposit completed successfully.\n";
            break;
        case clsBankClient::invalidAmount:
            cout << "\nInvalid amount. Deposit amount must be greater than zero.\n";
            break;

        case clsBankClient::transactionSaveFailed:
            cout << "\nDeposit failed. Could not save the updated balance.\n";
            break;
        default:
            cout << "\nUnexpected deposit result.\n";
            break;
        }
    }

    static double _readDepositAmount()
    {
        double depositAmount = 0;
        while (depositAmount <= 0)
        {
            depositAmount = clsInputValidation::readDoubleNumber("\nEnter the amount to deposit: ");
            if (depositAmount <= 0)

                cout << "\nInvalid amount. Please enter an amount greater than zero.\n";
        }
        return depositAmount;
    }

    // ____________________________________________
    static void _deposit()
    {
        string accountNumber = _readDepositAccountNumber();
        clsBankClient client = clsBankClient::find(accountNumber);
        _printClient(client);

        double depositAmount = _readDepositAmount();

        string confirmationMessage = "Are you sure you want to deposit " + to_string(depositAmount) + " to account number [" + accountNumber + "]?";
        bool sure = clsInputValidation::isSure(confirmationMessage);
        if (sure)
        {
            _clearScreen();
            clsBankClient::enTransactionResult enResult = client.deposit(depositAmount);
            _showDepositResult(enResult, client);
            cout << "- New Balance : " << client.getAccountBalance() << "\n";
        }
        else
            cout << "\nDeposit cancelled.\n";
    }

public:
    static void depositScreen()
    {
        _DrawScreenHeader("DEPOSIT SCREEN.");
        _deposit();
    }
};