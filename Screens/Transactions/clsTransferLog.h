#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsDate.h"
#include "global.h"

const string TRANSFER_FILE_NAME = "Data/TransferLogs.txt";
const string TRANSFER_SEP = "#//#";

class clsTransferLog
{

private:
    string _date;
    string _time;
    string _senderAccount;
    string _receiverAccount;
    double _newSenderBalance;
    double _newReceiverBalance;
    string _performedBy;

    // private constructor
    // Used when loading an existing transfer record from the file.
    clsTransferLog(
        const string &date,
        const string &time,
        const string &senderAccount,
        const string &receiverAccount,
        double newSenderBalance,
        double newReceiverBalance,
        const string &performedBy)
    {
        _date = date;
        _time = time;
        _senderAccount = senderAccount;
        _receiverAccount = receiverAccount;
        _newSenderBalance = newSenderBalance;
        _newReceiverBalance = newReceiverBalance;
        _performedBy = performedBy;
    }
    // ____________________________________________
    static string _convertTransferLogOjbectToLine(clsTransferLog transferLog, const string &separator = TRANSFER_SEP)
    {

        string transferLine = "";
        transferLine += transferLog._date + separator;
        transferLine += transferLog._time + separator;
        transferLine += transferLog._senderAccount + separator;
        transferLine += transferLog._receiverAccount + separator;
        transferLine += to_string(transferLog._newSenderBalance) + separator;
        transferLine += to_string(transferLog._newReceiverBalance) + separator;
        transferLine += transferLog._performedBy;
        return transferLine;
    }

    // ____________________________________________
    static clsTransferLog _convertTransferLineToObject(string transferLine, const string separator = TRANSFER_SEP)
    {
        vector<string> stVTransferLogs = clsString::splitString(transferLine, separator);

        return clsTransferLog(
            stVTransferLogs[0],
            stVTransferLogs[1],
            stVTransferLogs[2],
            stVTransferLogs[3],
            stod(stVTransferLogs[4]),
            stod(stVTransferLogs[5]),
            stVTransferLogs[6]);
    }

    // ____________________________________________
    static vector<clsTransferLog> _loadTransferLogsFromFile(string fileName = TRANSFER_FILE_NAME, const string separator = TRANSFER_SEP)
    {
        vector<clsTransferLog> vTransferLogs;
        fstream myFile;
        myFile.open(fileName, ios::in);
        if (myFile.is_open())
        {
            string line;
            while (getline(myFile, line))
            {
                clsTransferLog transferLogObject = _convertTransferLineToObject(line, separator);
                vTransferLogs.push_back(transferLogObject);
            }

            myFile.close();
        }
        return vTransferLogs;
    }

    // ____________________________________________
    static void _transferLog(const clsTransferLog &transferLogObject)
    {
        fstream myFile;
        myFile.open(TRANSFER_FILE_NAME, ios::out | ios::app);

        if (myFile.is_open())
        {
            myFile << _convertTransferLogOjbectToLine(transferLogObject) << endl;
            myFile.close();
        }
    }

    // ================================================
public:
    // ================================================

    // Constructor
    // Used when a new transfer happens.
    clsTransferLog(
        string senderAccount,
        string receiverAccount,
        double newSenderBalance,
        double newReceiverBalance)
    {
        _date = clsDate::dateToString(clsDate());
        _time = clsDate::getCurrentTime();
        _senderAccount = senderAccount;
        _receiverAccount = receiverAccount;
        _newSenderBalance = newSenderBalance;
        _newReceiverBalance = newReceiverBalance;
        _performedBy = currentUser.getUserName();
    }

    // Getters
    string getDate() const { return _date; }
    string getTime() const { return _time; }
    string getSenderAccount() const { return _senderAccount; }
    string getReceiverAccount() const { return _receiverAccount; }
    double getNewSenderBalance() const { return _newSenderBalance; }
    double getNewReceiverBalance() const { return _newReceiverBalance; }
    string getPerformedBy() const { return _performedBy; }

    // ____________________________________________
    static vector<clsTransferLog> getTransferLogs()
    {
        return _loadTransferLogsFromFile();
    }

    // ____________________________________________
    static void addTransferLog(const clsTransferLog &transferLogObject)
    {
        _transferLog(transferLogObject);
    }
};
