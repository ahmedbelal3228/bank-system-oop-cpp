#pragma once
#include <iostream>
#include <cstdlib>
#include "clsScreen.h"
#include "clsInputValidation.h"
#include "clsCurrencyListScreen.h"
#include "clsFindCurrencyScreen.h"
#include "clsUpdateCurrencyScreen.h"
using namespace std;

class clsCurrencyMenuScreen : protected clsScreen
{

    enum enCurrencyMenuOption
    {
        list = 1,
        find = 2,
        update = 3,
        calculator = 4,
        mainMenu
    };

    static short _readCurrencyMenuOption()
    {
        short option;
        short firstOptionNum = static_cast<short>(enCurrencyMenuOption::list);
        short lastOptionNum = static_cast<short>(enCurrencyMenuOption::mainMenu);
        string message = "Enter your choice: [1-" + to_string(lastOptionNum) + "]: ";
        short currencyUserOptionNum = clsInputValidation::readShortNumBetween(message, firstOptionNum, lastOptionNum);
        return currencyUserOptionNum;
    }

    static void _goBackToCurrencyMenu()
    {
        cout << "\n\n=================================================\n";
        cout << "Press any key to return to the Currency exchange Menu...";
        cout << "\n=================================================\n";
        cin.get();
        launchCurrencyMenu();
    }

    // **********************************
    static void _handleCurrencyMenuOptions(enCurrencyMenuOption enOption)
    {

        switch (enOption)
        {
        case enCurrencyMenuOption::list:
            _clearScreen();
            _showListCurrencyScreen();
            _goBackToCurrencyMenu();
            break;

        case enCurrencyMenuOption::find:
            _clearScreen();
            _showFindCurrencyScreen();
            _goBackToCurrencyMenu();
            break;

        case enCurrencyMenuOption::update:
            _clearScreen();
            _showUpdateCurrencyScreen();
            _goBackToCurrencyMenu();
            break;

        case enCurrencyMenuOption::calculator:
            _clearScreen();
            _showCurrencyCalculatorScreen();
            _goBackToCurrencyMenu();
            break;

        case enCurrencyMenuOption::mainMenu:
            _clearScreen();
            return;
        default:
            break;
        }
    }
    // ==============================================================================
    // ____________________________________________
    static void _showListCurrencyScreen()
    {
        clsCurrencyListScreen::showCurrencyListScreen();
    }

    // ____________________________________________
    static void _showFindCurrencyScreen()
    {
        clsFindCurrencyScreen::showFindCurrencyScreen();
    }

    // ____________________________________________
    static void _showUpdateCurrencyScreen()
    {
        clsUpdateCurrencyScreen::showUpdateCurrencyScreen();
    }

    static void _showCurrencyCalculatorScreen()
    {
        // call from its class
        cout << "\nCurrency list screen will be here\n";
    }

    static void _ShowMainMenuScreen()
    { // go to main menu
        cout << "\nCurrency list screen will be here\n";
    }

    // ____________________________________________
    static void _showCurrencyMenuList()
    {
        _clearScreen();
        _DrawScreenHeader("CURRENCY EXCHANGE SCREEN");
        cout << "\n===========================================\n";
        cout << "\tCurrency Exchange Menu\n";
        cout << "===========================================\n";
        cout << "\t[1] List Currencies\n";
        cout << "\t[2] Find Currency\n";
        cout << "\t[3] Update Currency Rate\n";
        cout << "\t[4] Currency Calculator\n";
        cout << "\t[5] Back to Main Menu\n";
        cout << "===========================================\n";
    }

    // ________________________________________________________________________________________

public:
    static void launchCurrencyMenu()
    {
        _showCurrencyMenuList();
        enCurrencyMenuOption enCurrencyUserChoice = static_cast<enCurrencyMenuOption>(_readCurrencyMenuOption());
        _handleCurrencyMenuOptions(enCurrencyUserChoice);
    };
};
