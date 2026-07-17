#pragma once
#include <iostream>
#include <string>
#include "clsScreen.h"
#include "clsBankClient.h"
#include "clsInputValidation.h"
#include "clsClientInputHelper.h"
#include "clsTransferLog.h"

class clsTransferScreen : protected clsScreen
{

private:
    // ____________________________________________
    static void _printClient(const clsBankClient &client)
    {
        cout << "\n___________________";
        cout << "\nFull Name      : " << client.fullName();
        cout << "\nAccount Number : " << client.getAccountNumber();
        cout << "\nCurrent Balance: " << client.getAccountBalance();
        cout << "\n________\n";
    }

    static double _readTransferAmount(string message = "\nEnter the amount to transfer: ")
    {
        double transferAmount = 0;
        while (transferAmount <= 0)
        {
            transferAmount = clsInputValidation::readDoubleNumber(message);
            if (transferAmount <= 0)

                cout << "\nThe transfer amount must be greater than zero. Please try again.\n";
        }
        return transferAmount;
    }

    static void _showTransferResult(clsBankClient::enTransactionResult enResult)
    {
        switch ((enResult))
        {
        case clsBankClient::transactionSucceeded:
            cout << "\nTransfer completed successfully. Both account balances have been updated.\n";
            break;

        case clsBankClient::invalidAmount:
            cout << "\nTransfer failed: the amount must be greater than zero.\n";
            break;

        case clsBankClient::insufficientBalance:
            cout << "\nTransfer failed: the sender has insufficient funds.\n";
            break;

        case clsBankClient::transactionSaveFailed:
            cout << "\nTransfer failed: the updated balances could not be saved.\n";
            break;

        default:
            cout << "\nTransfer failed due to an unexpected error. Please try again.\n";
            break;
        }
    }

    // ____________________________________________
    static void _transfer()
    {

        // Source Account num
        cout << "\n_________________________________\n";
        string senderAccountNum = clsClientInputHelper::readExistingAccountNum("Enter sender account number: ");
        clsBankClient senderClient = clsBankClient::find(senderAccountNum);
        _printClient(senderClient);

        // Destination Account num
        cout << "\n_________________________________\n";
        string receiverAccountNum = clsClientInputHelper::readExistingAccountNum("Enter receiver account number: ");
        // Prevent transfering to the same account
        if (senderAccountNum == receiverAccountNum)
        {
            cout << "\nTransfer cancelled: sender and receiver accounts must be different.\n";
            return;
        }

        clsBankClient receiverClient = clsBankClient::find(receiverAccountNum);
        _printClient(receiverClient);

        // Transfer Amount
        cout << "\n_________________________________\n";
        double transferAmount = _readTransferAmount();

        // Confirm
        // ____________________________________________
        string confirmationMessage = "Confirm transfer of [" + to_string(transferAmount) + "] to account [" + receiverAccountNum + "]? (y/n): ";
        if (!clsInputValidation::isSure(confirmationMessage))
            return;

        // Result
        // ____________________________________________
        clsBankClient::enTransactionResult enResult = senderClient.transfer(transferAmount, receiverClient);
        if (enResult == clsBankClient::enTransactionResult::transactionSucceeded)
        {
            // make a transfer log object
            clsTransferLog transferLog = clsTransferLog(senderAccountNum, receiverAccountNum, senderClient.getAccountBalance(), receiverClient.getAccountBalance());
            clsTransferLog::addTransferLog(transferLog);
        }
        _showTransferResult(enResult);

        // Print New Balance
        cout << "\n_________________________________\n";
        cout << "Sender Client:\n";
        _printClient(senderClient);
        cout << "\n_________________________________\n";
        cout << "Receiver Client: \n";
        _printClient(receiverClient);
    }

    // ==========================================================================================================
public:
    static void showTransferScreen()
    {
        _DrawScreenHeader("TRANSFER FUNDS");
        _transfer();
    }
};
