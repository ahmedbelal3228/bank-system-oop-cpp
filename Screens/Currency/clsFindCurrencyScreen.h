#pragma once
#include <iostream>
#include <iomanip>
#include <string>
#include "clsScreen.h"
#include "clsCurrency.h"
#include "clsInputValidation.h"

class clsFindCurrencyScreen : protected clsScreen
{

    enum enFindBy
    {
        findByCode = 1,
        findByCountry,
    };

    // ____________________________________________
    static short _readFindCurrencyMenuOption()
    {
        short firstOptionNum = static_cast<short>(enFindBy::findByCode);
        short lastOptionNum = static_cast<short>(enFindBy::findByCountry);
        string message = "Enter your choice: [" + to_string(firstOptionNum) + "-" + to_string(lastOptionNum) + "]: ";
        short userOptionNum = clsInputValidation::readShortNumBetween(message, firstOptionNum, lastOptionNum);
        return userOptionNum;
    }
    static void _displayFindByMenuOptions()
    {
        cout << "\n===========================================\n";
        cout << "\tFind Currency By\n";
        cout << "===========================================\n";
        cout << "\t[1] Currency Code\n";
        cout << "\t[2] Country Name\n";
        cout << "===========================================\n";
    }

    static void _printCurrencyCard(const clsCurrency &currency)
    {
        cout << "\nCurrency Card:";
        cout << "\n________________________________________";
        cout << "\nCountry       : " << currency.getCountryName();
        cout << "\nCurrency Code : " << currency.getcurrencyCode();
        cout << "\nCurrency Name : " << currency.getCurrencyName();
        cout << "\nRate / 1 USD  : " << fixed << setprecision(6) << currency.getRate();
        cout << "\n________________________________________\n";
    }

    // *******************************
    static void _handleFindByUserOption(enFindBy enUserOption)
    {
        switch (enUserOption)
        {
        case enFindBy::findByCode:

            break;

        case enFindBy::findByCountry:
            _findCurrencyByCountry();
            break;

        default:

            break;
        }
    }

    // ____________________________________________
    static void _findCurrencyByCode()
    {
        string currencyCode = clsInputValidation::readString("Enter Currency Code: ");
        clsCurrency currency = clsCurrency::findByCode(currencyCode);
        if (currency.isEmpty())
        {
            cout << "\nCurrency with code [" << currencyCode << "] was not found.\n";
            return;
        }
        _printCurrencyCard(currency);
    }

    // ____________________________________________
    static void _findCurrencyByCountry()
    {
        string countryName = clsInputValidation::readString("Enter Country Name: ");
        clsCurrency currency = clsCurrency::findByCountry(countryName);
        if (currency.isEmpty())
        {
            cout << "\nNo currency was found for country [" << countryName << "].\n";
            return;
        }
        _printCurrencyCard(currency);
    }

    // ________________________________________________________________________________________
public:
    static void showFindCurrencyScreen()
    {
        _DrawScreenHeader("FIND CURRENCY SCREEN");
        _displayFindByMenuOptions();
        _handleFindByUserOption(static_cast<enFindBy>(_readFindCurrencyMenuOption()));
    }
};
