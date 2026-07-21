#pragma once
#include <iostream>
#include <cstdlib>
#include "clsScreen.h"
#include "clsClientsListScreen.h"
#include "clsAddNewClientScreen.h"
#include "clsDeleteClientScreen.h"
#include "clsUpdateClientScreen.h"
#include "clsFindClientScreen.h"
#include "clsTransactionMenuScreen.h"
#include "clsUtilL.h"
#include "clsInputValidation.h"
#include "clsUsersMainScreen.h"
#include "global.h"
#include "clsLoginRegisterScreen.h"
#include "clsCurrencyMenuScreen.h"

using namespace std;

class clsMainScreen : protected clsScreen
{

private:
    enum enMainMenuOptions
    {
        showClients = 1,
        addNewClient = 2,
        deleteClient = 3,
        updateClient = 4,
        findClient = 5,
        transactions = 6,
        manageUsers = 7,
        showLoginRegisters = 8,
        currencyExchange = 9,
        exit
    };

    // * * * * * * * * * * * * * * * * * * * * * * * * *
    // ____________________________________________
    static void _handleMainMenuOption(enMainMenuOptions enUserOption)
    {
        switch (enUserOption)
        {
        case enMainMenuOptions::showClients:
            _clearScreen();
            _showAllClientsScreen();
            _goBackToMainMenu();
            break;

        case enMainMenuOptions::addNewClient:
            _clearScreen();
            _showAddNewClientScreen();
            _goBackToMainMenu();
            break;
            ;

        case enMainMenuOptions::deleteClient:
            _clearScreen();
            _showDeleteClientScreen();
            _goBackToMainMenu();
            break;

        case enMainMenuOptions::updateClient:
            _clearScreen();
            _showUpdateClientScreen();
            _goBackToMainMenu();
            break;

        case enMainMenuOptions::findClient:
            _clearScreen();
            _showFindClientScreen();
            _goBackToMainMenu();
            break;

        case enMainMenuOptions::transactions:
            _clearScreen();
            _showTransactionScreen();
            _goBackToMainMenu();
            break;

        case enMainMenuOptions::manageUsers:
            _clearScreen();
            _showManageUserScreen();
            _goBackToMainMenu();
            break;

        case enMainMenuOptions::showLoginRegisters:
            _clearScreen();
            _showLoginRegistersScreen();
            _goBackToMainMenu();
            break;

        case enMainMenuOptions::currencyExchange:
            _clearScreen();
            _showCurrencyExchangeScreen();
            break;

        case enMainMenuOptions::exit:
            _clearScreen();
            _showLogoutScreen();

            break;

        default:
            break;
        }
    }

    // ____________________________________________
    static short _readMainMenuOption()
    {
        short firstOption = static_cast<short>(enMainMenuOptions::showClients);
        short lastOption = static_cast<short>(enMainMenuOptions::exit);
        string message = "Enter your choice: [1-" + to_string(lastOption) + "]: ";
        short choice = clsInputValidation::readShortNumBetween(message, firstOption, lastOption);
        return choice;
    }

    // ____________________________________________
    static void _goBackToMainMenu()
    {
        cout << "\n\n===========================================\n";
        cout << "Press any key to return to the Main Menu...";
        cout << "\n===========================================\n";
        cin.get(); // pause
        launchMainMenu();
    }
    // ____________________________________________
    static void _showMainMenu()
    {

        _DrawScreenHeader(" MAIN MENU SCREEN");
        cout << "===========================================\n";
        cout << "\t[1] Show Clients\n";
        cout << "\t[2] Add New Client\n";
        cout << "\t[3] Delete Client\n";
        cout << "\t[4] Update Client\n";
        cout << "\t[5] Find Client\n";
        cout << "\t[6] Transactions\n";
        cout << "\t[7] Manage Users\n";
        cout << "\t[8] Show Login Registers\n";
        cout << "\t[9] Currency Exchange\n";
        cout << "\t[10] Exit\n";
        cout << "===========================================\n";
    }

    // ____________________________________________
    static void _showAllClientsScreen()
    {
        clsClientsListScreen::showClientListScreen();
    }
    // ____________________________________________
    static void _showAddNewClientScreen()
    {

        clsAddNewClientScreen::addNewClientScreen();
    }
    // ____________________________________________
    static void _showDeleteClientScreen()
    {
        clsDeleteClientScreen::deleteClientScreen();
    }

    // ____________________________________________
    static void _showUpdateClientScreen()
    {
        clsUpdateClientScreen::updateClientScreen();
    }

    // ____________________________________________
    static void _showFindClientScreen()
    {
        clsFindClientScreen::findClientScreen();
    }

    // ____________________________________________
    static void _showTransactionScreen()
    {
        clsTransactionMenuScreen::launchTransactionMenu();
    }

    // ____________________________________________
    static void _showManageUserScreen()
    {
        clsUsersMainScreen::launchUsersMenuScreen();
    }

    static void _showLoginRegistersScreen()
    {

        clsLoginRegisterScreen::showLoginRegisterScreen();
    }

    // ____________________________________________
    static void _showLogoutScreen()
    {

        _clearScreen();
        currentUser = clsUser::_getEmptyUserOjbect();
    }

    // ____________________________________________
    static void _showCurrencyExchangeScreen()
    {
        clsCurrencyMenuScreen::launchCurrencyMenu();
    }

    // ____________________________________________
public:
    static void launchMainMenu()
    {
        _clearScreen();
        _showMainMenu();
        enMainMenuOptions enUserChoice = static_cast<enMainMenuOptions>(_readMainMenuOption());
        _handleMainMenuOption(enUserChoice);
    }
};