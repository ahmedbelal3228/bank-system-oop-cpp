#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include "clsPerson.h"
#include "clsString.h"
// Start of the program
// -------------------
const string CLIENTS_FILENAME = "Data/Clients.txt";
const string CLIENTS_SEP = "#//#";
class clsBankClient : public clsPerson
{
private:
    string _accountNumber;
    string _pinCode;
    double _accountBalance;
    bool _markForDelete = false;
    enum enMode
    {
        emptyMode = 0,
        updateMode = 1,
        addNewMode
    };
    enMode _mode;

    // -------------------
    static clsBankClient _convertLineToClientObject(string line, string CLIENTS_sep = CLIENTS_SEP)
    {
        vector<string> vClientData;
        // split the line based on the CLIENTS_sep
        // fill the vector with the client data
        vClientData = clsString::splitString(line, CLIENTS_sep);
        // fill the object by indexing the vector
        return clsBankClient(enMode::updateMode, vClientData[0], vClientData[1], vClientData[2], vClientData[3], vClientData[4], vClientData[5], stod(vClientData[6]));
    }

    // ------------------
    static string _convertClientOjbectToLine(clsBankClient clientObj, string CLIENTS_sep = CLIENTS_SEP)
    {
        string stClientRecord = "";
        stClientRecord += clientObj.getFirstName() + CLIENTS_sep;
        stClientRecord += clientObj.getLastName() + CLIENTS_sep;
        stClientRecord += clientObj.getEmail() + CLIENTS_sep;
        stClientRecord += clientObj.getPhone() + CLIENTS_sep;
        stClientRecord += clientObj.getAccountNumber() + CLIENTS_sep;
        stClientRecord += clientObj.getPinCode() + CLIENTS_sep;
        stClientRecord += to_string(clientObj.getAccountBalance());

        return stClientRecord;
    }

    // ***************************************************************
    static void _saveClientsToDataFile(vector<clsBankClient> vClients, string CLIENTS_fileName = CLIENTS_FILENAME)
    {

        // open the file (overwrite)
        fstream myFile;
        myFile.open(CLIENTS_fileName, ios::out);
        string recordLine;
        // traverse the clients objects
        if (myFile.is_open())
        {
            // for each ojbect:
            for (clsBankClient &c : vClients)
            {

                if (!c._markForDelete)
                {
                    // convert the object the a string record
                    recordLine = _convertClientOjbectToLine(c);
                    // write it in the file
                    myFile << recordLine << endl;
                }
            }
            myFile.close();
        }
    }

    // ------------------
    void _addOneRecordToFile(string stRecord, string CLIENTS_fileName = CLIENTS_FILENAME)
    {

        fstream myFile;
        myFile.open(CLIENTS_fileName, ios::out | ios::app);
        if (myFile.is_open())
        {
            myFile << stRecord << endl;
            myFile.close();
        }
    }

    // ------------------
    void _AddNew()
    {
        _addOneRecordToFile(_convertClientOjbectToLine(*this));
    }

    // ------------------------
    static clsBankClient _getEmptyClientObject()
    {
        return clsBankClient(enMode::emptyMode, "", "", "", "", "", "", 0);
    }

    // ----------------------
    // ------------------
    void _update()
    {
        vector<clsBankClient> vClients;
        vClients = _loadClientsFromFile();

        // loop to get the matched client
        for (clsBankClient &c : vClients)
        {
            if (c.getAccountNumber() == getAccountNumber())
            {
                c = *this;
                break;
            }
        }

        _saveClientsToDataFile(vClients);
    }
    // * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * *
    // PUBLIC
    // * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * *
public:
    // Constructor

    clsBankClient(enMode mode, string firstName, string lastName, string email, string phone, string accountNumber, string pinCode, float accountBalance)
        : clsPerson(firstName, lastName, email, phone)
    {
        _mode = mode;
        _accountNumber = accountNumber;
        _pinCode = pinCode;
        _accountBalance = accountBalance;
    }

    // ____________________________________________
    enum enTransactionResult
    {
        transactionSucceeded = 1,
        invalidAmount,
        insufficientBalance,
        transactionSaveFailed

    };

    bool isEmpty() { return (_mode == enMode::emptyMode); }

    // Getters
    string getAccountNumber() const { return _accountNumber; }
    string getPinCode() const { return _pinCode; }
    float getAccountBalance() const { return _accountBalance; }

    // setters
    void setPinCode(string pinCode) { _pinCode = pinCode; }
    void setAccountBalance(float accountBalance) { _accountBalance = accountBalance; }

    // ********************************************************************************************************************************
    // ------------------------------------------------------ UTIL FUNCTIONS ------------------------------------------------------
    // ********************************************************************************************************************************

    static double calcTotalBalance()
    {
        double totalBalance = 0;
        vector<clsBankClient> vClients = _loadClientsFromFile();
        for (auto it = vClients.begin(); it != vClients.end(); ++it)
        {

            totalBalance += (*it).getAccountBalance();
        }

        return totalBalance;
    }

    // ********************************************************************************************************************************

    // ********************************************************************************************************************************
    // ------------------------------------------------------ FIND ------------------------------------------------------
    // ********************************************************************************************************************************

    static clsBankClient find(string accountNumber)
    {
        // open the file

        fstream myFile;
        // open the file (read mode)
        myFile.open(CLIENTS_FILENAME, ios::in);
        if (myFile.is_open())
        {
            string line;
            while (getline(myFile, line))
            {
                clsBankClient client = _convertLineToClientObject(line, CLIENTS_SEP);
                if (client.getAccountNumber() == accountNumber)
                {
                    myFile.close();
                    return client;
                }
            }
            myFile.close();
        }
        return _getEmptyClientObject();
    }

    // ********************************************************************************************************************************

    // ********************************************************************************************************************************
    // ------------------------------------------------------ UPDATE ------------------------------------------------------
    // ********************************************************************************************************************************

    // ------------------
    enum enSaveResult
    {
        saveFailed = 0,
        saveSucceeded = 1,
        failedAccountNumberExist,
    };

    // ********************************************************************************************************************************

    // ********************************************************************************************************************************
    // ------------------------------------------------------ ADD ------------------------------------------------------
    // ********************************************************************************************************************************

    static clsBankClient GetAddNewClientOjbect(const string &accountNumber)
    {
        return clsBankClient(enMode::addNewMode, "", "", "", "", accountNumber, "", 0);
    }

    // ********************************************************************************************************************************

    // ********************************************************************************************************************************
    // ------------------------------------------------------ DELETE ------------------------------------------------------
    // ********************************************************************************************************************************

    // ------------------
    bool Delete()
    {
        vector<clsBankClient> vClients = _loadClientsFromFile();
        for (auto it = vClients.begin(); it != vClients.end(); ++it)
        {
            if ((*it).getAccountNumber() == _accountNumber)
            {
                vClients.erase(it);
                _saveClientsToDataFile(vClients);
                *this = _getEmptyClientObject();
                return true;
            }
        }
        return false;
    }

    // ********************************************************************************************************************************
    // ------------------------------------------------------ CONSOLE PROGRAM ------------------------------------------------------
    // ********************************************************************************************************************************

    static vector<clsBankClient> getClinetsList()
    {
        return _loadClientsFromFile();
    }

    // ********************************************************************************************************************************

    // ********************************************************************************************************************************
    // ------------------------------------------------------ TRANSACTIONS ------------------------------------------------------
    // ********************************************************************************************************************************

    // ____________________________________________
    enTransactionResult deposit(const double &amount)
    {
        // A deposit must be a positive number.
        // If the amount is zero or negative, stop the operation before changing the balance.
        if (amount <= 0)
            return enTransactionResult::invalidAmount;

        // Save the current balance so we can restore it if saving to the file fails.
        double oldBalance = _accountBalance;

        // Apply the deposit in memory first.
        _accountBalance += amount;

        // Try to save the updated client data to the file.
        enSaveResult saveResult = save();

        // If saving failed, undo the balance change in memory.
        if (saveResult != enSaveResult::saveSucceeded)
        {
            _accountBalance = oldBalance;
            return enTransactionResult::transactionSaveFailed;
        }

        // The balance was updated and saved successfully.
        return enTransactionResult::transactionSucceeded;
    }

    enTransactionResult withdraw(const double &amount)
    {
        // A withdrawal must be a positive number.
        // If the amount is zero or negative, stop the operation before changing the balance.
        if (amount <= 0)
            return enTransactionResult::invalidAmount;

        // The client cannot withdraw more than the available balance.
        if (amount > _accountBalance)
            return enTransactionResult::insufficientBalance;
        // Save the current balance so we can restore it if saving to the file fails.
        double oldBalance = _accountBalance;

        // Apply the withdrawal in memory first.
        _accountBalance -= amount;

        // Try to save the updated client data to the file.
        enSaveResult saveResult = save();

        // If saving failed, undo the balance change in memory.
        if (saveResult != enSaveResult::saveSucceeded)
        {
            _accountBalance = oldBalance;
            return enTransactionResult::transactionSaveFailed;
        }

        // The balance was updated and saved successfully.
        return enTransactionResult::transactionSucceeded;
    }

    // ____________________________________________
    enTransactionResult transfer(const double &amount, clsBankClient &destinationClient)
    {
        if (amount <= 0)
            return enTransactionResult::invalidAmount;
        if (amount > _accountBalance)
            return enTransactionResult::insufficientBalance;

        // Withdraw from the sender first.
        enTransactionResult enWithdrawResult = withdraw(amount);
        if (enWithdrawResult != enTransactionResult::transactionSucceeded)
            return enWithdrawResult;

        // Deposit to the receiver only if withdrawal succeeded.
        enTransactionResult enDepositResult = destinationClient.deposit(amount);
        if (enDepositResult != enTransactionResult::transactionSucceeded)
            return enDepositResult;

        return enTransactionResult::transactionSucceeded;
    }

    // ********************************************************************************************************************************

    // ********************
    // ------------------
    enSaveResult save()
    {

        switch (_mode)
        {
        // if ojbect not found
        case enMode::emptyMode:
            return enSaveResult::saveFailed;

        // if the ojbect found
        case enMode::updateMode:
            _update();
            return enSaveResult::saveSucceeded;

            // -----------
        case enMode::addNewMode:
            if (clsBankClient::isClientExist(_accountNumber))
                return enSaveResult::failedAccountNumberExist;

            else
            {
                _AddNew();
                _mode = enMode::updateMode;
                return enSaveResult::saveSucceeded;
            }

        default:
            return enSaveResult::saveFailed;
        }
    }

    // ------------------
    static bool isClientExist(const string &accountNumber)
    {
        clsBankClient client = find(accountNumber);
        return (!client.isEmpty());
    }

    // ***************************************************************
    static vector<clsBankClient> _loadClientsFromFile(string CLIENTS_fileName = CLIENTS_FILENAME)
    {
        vector<clsBankClient> vClients;
        fstream myFile;
        myFile.open(CLIENTS_fileName, ios::in); // read mode

        if (myFile.is_open())
        {
            string line;
            while (getline(myFile, line))
            {
                clsBankClient client = _convertLineToClientObject(line, CLIENTS_SEP);
                vClients.push_back(client);
            }
            myFile.close();
        }

        return vClients;
    }
};
// ------------------

// ********************************************************************************************************************************
