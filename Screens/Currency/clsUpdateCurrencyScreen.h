#pragma once
#include <iostream>
#include <iomanip>
#include <string>
#include "clsScreen.h"
#include "clsCurrency.h"
#include "clsInputValidation.h"

/*
Logic :

1.  find the currency ojbect (by country or by code)
2. use the object's updateRate function
3. don

*/

class clsUpdateCurrencyScreen : protected clsScreen
{

    static void _displayFindByMenuOptions()
    {
        cout << "\n===========================================\n";
        cout << "\tFind Currency By\n";
        cout << "===========================================\n";
        cout << "\t[1] Currency Code\n";
        cout << "\t[2] Country Name\n";
        cout << "===========================================\n";
    }

    // ____________________________________________
    static short _readFindCurrencyMenuOption()
    {
        string message = "Enter your choice: [1 - 2]: ";
        short userOptionNum = clsInputValidation::readShortNumBetween(message, 1, 2);
        return userOptionNum;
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

    // ____________________________________________
    static clsCurrency _findCurrency()
    {

        // ask whether to search by name or code
        _displayFindByMenuOptions();
        short userChoice = _readFindCurrencyMenuOption();

        if (userChoice == 1)
        {
            string currencyCode = clsInputValidation::readString("Enter currency code: ");
            return clsCurrency::findByCode(currencyCode);
        }

        string countryName = clsInputValidation::readString("Enter currency name: ");
        return clsCurrency::findByCountry(countryName);
    }

    // ____________________________________________
    static void _updateCurrency()
    {

        clsCurrency currency = _findCurrency();
        if (currency.isEmpty())
        {
            cout << "\nCurrency was not found.\n";
            return;
        }

        _printCurrencyCard(currency);
        string confirmationMessage = "Are you sure you want to update the rate of this Currency [y/n]:";

        if (!clsInputValidation::isSure(confirmationMessage))
            return;
        float newRate = clsInputValidation::readFloatNumber("Enter new currency: ");
        currency.updateRate(newRate);
        cout << "\nCurrency rate updated successfully.\n";
        _printCurrencyCard(currency);
    }

public:
    static void showUpdateCurrencyScreen()
    {
        _DrawScreenHeader("UPDATE CURRENCY RATE");

        _updateCurrency();
    }
};