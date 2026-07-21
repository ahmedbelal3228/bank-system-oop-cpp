#pragma once
#include <iostream>
#include <iomanip>
#include <string>
#include "clsScreen.h"
#include "clsCurrency.h"
#include "clsString.h"
using namespace std;

class clsCurrencyListScreen : protected clsScreen
{

    // ____________________________________________
    static void _displayCurrencyRecord(const clsCurrency &currency, int n)
    {
        cout << "| " << left << setw(5) << n
             << "| " << left << setw(30) << currency.getCountryName()
             << "| " << left << setw(10) << currency.getcurrencyCode()
             << "| " << left << setw(45) << currency.getCurrencyName()
             << "| " << right << setw(15) << fixed << setprecision(6) << currency.getRate()
             << " |\n";
    }

    // ____________________________________________
    static void printHorizontalTableBorder()
    {
        cout << string(117, '-') << "\n";
    }

    // ____________________________________________
    static void _printTableHeader()
    {
        printHorizontalTableBorder();
        cout << "| " << left << setw(5) << "No."
             << "| " << left << setw(30) << "Country"
             << "| " << left << setw(10) << "Code"
             << "| " << left << setw(45) << "Currency Name"
             << "| " << right << setw(15) << "Rate / 1 USD"
             << " |\n";
        printHorizontalTableBorder();
    }

    static void _showCurrencyList()
    {
        vector<clsCurrency> vCurrencies = clsCurrency::getCurrencyList();
        int n = 1;

        cout << "\n\t\t\t\tCurrency List (" << vCurrencies.size() << ") Currency(s).\n\n";

        _printTableHeader();

        if (vCurrencies.empty())
        {
            cout << "| " << left << setw(113) << "No currencies available in the system." << " |\n";
        }
        else
        {
            for (clsCurrency &c : vCurrencies)
            {

                _displayCurrencyRecord(c, n++);
            }
        }

        printHorizontalTableBorder();
    }

public:
    static void showCurrencyListScreen()
    {
        _DrawScreenHeader("CURRENCY LIST SCREEN");
        _showCurrencyList();
    }
};
