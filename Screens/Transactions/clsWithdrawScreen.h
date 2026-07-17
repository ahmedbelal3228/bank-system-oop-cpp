#pragma once
#include <iostream>
#include <iomanip>
#include <string>
#include "clsScreen.h"
#include "clsBankClient.h"
#include "clsInputValidation.h"
#include "clsClientInputHelper.h"

class clsWithdrawScreen : protected clsScreen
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
    // ____________________________________________
    static string _readWithdrawAccountNumber()
    {
        return clsClientInputHelper::readExistingAccountNum("\nEnter account number to withdraw: ");
    }

    // ____________________________________________
    // ____________________________________________
    static void _showWithdrawResult(clsBankClient::enTransactionResult enResult, const clsBankClient &client)
    {
        switch (enResult)
        {

        case clsBankClient::transactionSucceeded:
            cout << "\nWithdraw completed successfully.\n";
            break;

        case clsBankClient::insufficientBalance:
            cout << "\nWithdrawal failed. Insufficient balance.\n";
            cout << "- Available balance: " << client.getAccountBalance() << endl;

        case clsBankClient::invalidAmount:
            cout << "\nInvalid amount. Withdraw amount must be greater than zero.\n";
            break;

        case clsBankClient::transactionSaveFailed:
            cout << "\nDeposit failed. Could not save the updated balance.\n";
            break;
        }
    }

    static double _readWithdrawAmount()
    {
        double withdrawAmount = 0;
        while (withdrawAmount <= 0)
        {
            withdrawAmount = clsInputValidation::readDoubleNumber("Enter the amount to withdraw: ");
            if (withdrawAmount <= 0)
                cout << "\nInvalid amount. Please enter an amount greater than zero.\n";
        }
        return withdrawAmount;
    }

    static void _withdraw()
    {
        string accountNumber = _readWithdrawAccountNumber();
        clsBankClient client = clsBankClient::find(accountNumber);
        _printClient(client);
        double withdrawAmount = _readWithdrawAmount();

        string confirmationMessage = "Are you sure you want to withdraw " + to_string(withdrawAmount) + " from account number [" + accountNumber + "]?";
        bool sure = clsInputValidation::isSure(confirmationMessage);

        if (sure)
        {
            clsBankClient::enTransactionResult enResult = client.withdraw(withdrawAmount);
            _showWithdrawResult(enResult, client);
            cout << "- New Balance : " << client.getAccountBalance() << "\n";
        }
        else
            cout << "\nDeposit cancelled.\n";
    }

public:
    static void withdrawScreen()
    {
        _DrawScreenHeader("WITHDRAW SCREEN.");
        _withdraw();
    }
};