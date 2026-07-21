#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include "clsString.h"
using namespace std;

string CURRENCY_FILE_NAME = "Data/Currencies.txt";
string CURRENCY_SEP = "#//#";
class clsCurrency
{
    /*
    what should the currency has :
    1. _mode W
    2. country R
    3. code  R
    4. rate W


    Line example :
    Egypt#//#EGP#//#Egyptian Pound#//#24.591999
    */

private:
    enum enMode
    {
        emptyMode = 0,
        updateMode = 1
    };

    enMode _mode;
    string _countryName;
    string _currencyCode;
    string _currencyName;
    float _rate;

    // ____________________________________________
    static string _convertCurrencyObjectToLine(clsCurrency vCurrency)
    {
        string line = "";
        line += vCurrency.getCountryName() + CURRENCY_SEP;
        line += vCurrency.getcurrencyCode() + CURRENCY_SEP;
        line += vCurrency.getCurrencyName() + CURRENCY_SEP;
        line += to_string(vCurrency.getRate());

        return line;
    }

    // ____________________________________________
    static clsCurrency _ConvertLineToCurrencyObject(string line)

    {

        vector<string> stVCurrency = clsString::splitString(line, CURRENCY_SEP);
        clsCurrency currencyOjbect = clsCurrency(enMode::updateMode, stVCurrency[0], stVCurrency[1], stVCurrency[2], stof(stVCurrency[3]));
        return currencyOjbect;
    }

    // ____________________________________________
    static void _saveCurrencyObjectsToFile(vector<clsCurrency> vCurrencys)
    {

        fstream myFile;
        myFile.open(CURRENCY_FILE_NAME, ios::out); // overwrite
        if (myFile.is_open())
        {
            string line;
            for (clsCurrency &c : vCurrencys)
            {
                line = _convertCurrencyObjectToLine(c);
                myFile << line << endl;
            }
            myFile.close();
        }
    }

    // ____________________________________________
    static vector<clsCurrency> _loadCurrencyDataFromFile()
    {

        vector<clsCurrency> vCurrencys;
        fstream myFile;
        myFile.open(CURRENCY_FILE_NAME, ios::in); // read mode

        if (myFile.is_open())
        {
            string line;
            while (getline(myFile, line))
            {
                clsCurrency currencyObject = _ConvertLineToCurrencyObject(line);
                vCurrencys.push_back(currencyObject);
            }

            myFile.close();
        }

        return vCurrencys;
    }

    // ____________________________________________
    static clsCurrency _getEmptyCurrencyObject()
    {
        return clsCurrency(enMode::emptyMode, "", "", "", 0);
    }

    // ____________________________________________
    void _update()
    {

        vector<clsCurrency> vCurrencys = _loadCurrencyDataFromFile();

        for (clsCurrency &c : vCurrencys)
        {
            if (c.getcurrencyCode() == getcurrencyCode())
            {
                c = *this;
                break;
            }
        }
        _saveCurrencyObjectsToFile(vCurrencys);
    }

    // ____________________________________________
public:
    // Constructor
    clsCurrency(enMode mode, string countryName, string currencyCode, string currencyName, float rate)
    {

        _mode = mode;
        _countryName = countryName;
        _currencyCode = currencyCode;
        _currencyName = currencyName;
        _rate = rate;
    }
    // ____________________________________________
    // getters
    string getCountryName() const { return _countryName; };
    string getcurrencyCode() const { return _currencyCode; };
    string getCurrencyName() const { return _currencyName; };
    float getRate() const { return _rate; };
    // ____________________________________________

    // ____________________________________________
    static clsCurrency findByCode(string currencyCode)
    {

        currencyCode = clsString::convertStringToUpper(currencyCode);
        fstream myFile;
        myFile.open(CURRENCY_FILE_NAME, ios::in); // read mode
        if (myFile.is_open())
        {
            string line;
            while (getline(myFile, line))
            {
                clsCurrency currencyObject = _ConvertLineToCurrencyObject(line);
                if (currencyObject.getcurrencyCode() == currencyCode)
                {
                    myFile.close();
                    return currencyObject;
                }
            }
            myFile.close();
        }
        return _getEmptyCurrencyObject();
    }

    // ____________________________________________
    static clsCurrency findByCountry(string countryName)
    {
        countryName = clsString::convertStringToUpper(countryName);

        fstream myFile;
        myFile.open(CURRENCY_FILE_NAME, ios::in); // read mode

        if (myFile.is_open())
        {

            string line;
            while (getline(myFile, line))
            {
                clsCurrency currencyObject = _ConvertLineToCurrencyObject(line);
                if (clsString::convertStringToUpper(currencyObject.getCountryName()) == countryName)
                {
                    myFile.close();
                    return currencyObject;
                }
            }

            myFile.close();
        }
        return _getEmptyCurrencyObject();
    }

    // ____________________________________________
    void updateRate(float newRate)
    {
        _rate = newRate;
        _update();
    };

    // ____________________________________________
    static bool isCurrencyExist(string currencyCode)
    {
        clsCurrency currency = findByCode(currencyCode);
        return (!currency.isEmpty());
    }

    // ____________________________________________
    bool isEmpty()
    {
        return (_mode == enMode::emptyMode);
    }

    // ____________________________________________
    static vector<clsCurrency> getCurrencyList()
    {
        return _loadCurrencyDataFromFile();
    }
};
