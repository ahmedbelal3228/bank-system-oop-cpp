#pragma once
#include <iostream>
#include <cstdlib>
#include "clsScreen.h"
#include "clsFindClientScreen.h"
#include "clsMainScreen.h"
#include "clsUtilL.h"
#include "clsInputValidation.h"
#include "clsDepositScreen.h"
#include "clsWithdrawScreen.h"
#include "clsBalancesListScreen.h"
#include "clsTransferScreen.h"
#include "clsTransferLogsScreen.h"

class clsTransactionMenuScreen : protected clsScreen
{
private:
    enum enTransactionsMenuOption
    {
        deposit = 1,
        withdraw = 2,
        showTotalBalance = 3,
        transfer = 4,
        showTransferLogs = 5,
        mainMenu
    };

    static void _handleTransactionMenuOption(enTransactionsMenuOption enTransactionUserChoice)
    {

        switch (enTransactionUserChoice)
        {
        case enTransactionsMenuOption::deposit:
            _clearScreen();
            _showDepositScreen();
            _goBackToTransactionMenu();
            break;

        case enTransactionsMenuOption::withdraw:
            _clearScreen();
            _showWithdrawScreen();
            _goBackToTransactionMenu();
            break;

        case enTransactionsMenuOption::showTotalBalance:
            _clearScreen();
            _showTotalBalancesScreen();
            _goBackToTransactionMenu();
            break;

        case enTransactionsMenuOption::transfer:
            _clearScreen();
            _showTransferScreen();
            _goBackToTransactionMenu();
            break;

        case enTransactionsMenuOption::showTransferLogs:
            _clearScreen();
            _showTransferLogsScreen();
            _goBackToTransactionMenu();
            break;

        case enTransactionsMenuOption::mainMenu:
            _clearScreen();
            return;

        default:
            break;
        }
    }

    // ____________________________________________
    static void _showDepositScreen()
    {

        clsDepositScreen::depositScreen();
    }

    // ____________________________________________
    static void _showWithdrawScreen()
    {
        clsWithdrawScreen::withdrawScreen();
    }

    // ____________________________________________
    static void _showTotalBalancesScreen()
    {
        clsBalancesListScreen::balancesListScreen();
    }

    // ____________________________________________
    static void _showTransferScreen()
    {
        clsTransferScreen::showTransferScreen();
    }

    // ____________________________________________
    static void _showTransferLogsScreen()
    {
        clsTransferLogsScreen::showTransferLogScreen();
    }

    // ____________________________________________
    static short _readTransactionMenuOption()
    {

        short firstOptionNum = static_cast<short>(enTransactionsMenuOption::deposit);
        short lastOptionNum = static_cast<short>(enTransactionsMenuOption::mainMenu);
        string message = "Enter your choice: [1-" + to_string(lastOptionNum) + "]: ";
        short transactionUserOptionNum = clsInputValidation::readShortNumBetween(message, firstOptionNum, lastOptionNum);
        return transactionUserOptionNum;
    }

    // ____________________________________________
    static void _goBackToTransactionMenu()
    {
        cout << "\n\n=================================================\n";
        cout << "Press any key to return to the Transactions Menu...";
        cout << "\n=================================================\n";
        cin.get();
        launchTransactionMenu();
    }

    // ____________________________________________
    static void _showTransactionMenuOptions()
    {
        _clearScreen();
        _DrawScreenHeader("TRANSACTION SCREEN.");
        cout << "\n===========================================\n";
        cout << "\tTransactions Menu\n";
        cout << "===========================================\n";
        cout << "\t[1] Deposit\n";
        cout << "\t[2] Withdraw\n";
        cout << "\t[3] Total Balances\n";
        cout << "\t[4] Transfer\n";
        cout << "\t[5] Show Transfer Logs\n";
        cout << "\t[6] Back to Main Menu\n";
        cout << "===========================================\n";
    }

    // ________________________________________________________________________________________
public:
    static void launchTransactionMenu()
    {
        // Stop this screen if the current user does not have permission.
        if (!checkAccessRights(clsUser::pTransactions))
            return;

        _showTransactionMenuOptions();
        enTransactionsMenuOption enTransactionUserChoice = static_cast<enTransactionsMenuOption>(_readTransactionMenuOption());
        _handleTransactionMenuOption(enTransactionUserChoice);
    }
};
