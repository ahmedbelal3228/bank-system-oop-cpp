#pragma once
#include <iostream>
#include <iomanip>
#include <string>
#include "clsBankClient.h"
#include "clsInputValidation.h"
using namespace std;

class clsClientInputHelper
{
public:
    // ____________________________________________
    static string readExistingAccountNum(string message = "Enter the account number: ")
    {
        while (true)
        {
            string accountNumber = clsInputValidation::readString(message);

            if (clsBankClient::isClientExist(accountNumber))
                return accountNumber;
            cout << "\nNo client found with this account number.\n";
            cout << "Please try again.\n";
        }
    }
};