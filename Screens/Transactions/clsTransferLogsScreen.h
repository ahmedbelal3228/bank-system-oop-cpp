#pragma once
#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include "clsScreen.h"
#include "clsTransferLog.h"
using namespace std;

class clsTransferLogsScreen : protected clsScreen
{
private:
    // ____________________________________________
    static void _printHorizontalTableBorder()
    {
        cout << string(134, '-') << "\n";
    }

    static void _printTableHeader()
    {
        _printHorizontalTableBorder();

        cout << "| " << left << setw(5) << "Num"
             << "| " << left << setw(12) << "Date"
             << "| " << left << setw(10) << "Time"
             << "| " << left << setw(18) << "Sender Account"
             << "| " << left << setw(18) << "Receiver Account"
             << "| " << right << setw(18) << "Sender Balance"
             << "| " << right << setw(18) << "Receiver Balance"
             << "| " << left << setw(18) << "Performed By"
             << "|\n";

        _printHorizontalTableBorder();
    }

    // ____________________________________________
    static void _displayTransferLogRecord(
        const clsTransferLog &transferLog,
        int number)
    {
        cout << "| " << left << setw(5) << number
             << "| " << left << setw(12) << transferLog.getDate()
             << "| " << left << setw(10) << transferLog.getTime()
             << "| " << left << setw(18) << transferLog.getSenderAccount()
             << "| " << left << setw(18) << transferLog.getReceiverAccount()
             << "| " << right << fixed << setprecision(2) << setw(18)
             << transferLog.getNewSenderBalance()
             << "| " << right << fixed << setprecision(2) << setw(18)
             << transferLog.getNewReceiverBalance()
             << "| " << left << setw(18) << transferLog.getPerformedBy()
             << "|\n";
    }

    // ____________________________________________
    static void _showTransferLog()
    {

        //

        vector<clsTransferLog> transferLogs =
            clsTransferLog::getTransferLogs();

        cout << "\n\t\t\tTransfer Log List ("
             << transferLogs.size()
             << ") Record(s).\n";

        _printTableHeader();

        if (transferLogs.empty())
        {
            cout << "| " << left << setw(131)
                 << "No Transfer Records Available In the System!"
                 << "|\n";
        }
        else
        {
            int number = 1;

            for (const clsTransferLog &transferLog : transferLogs)
            {
                _displayTransferLogRecord(transferLog, number++);
            }
        }

        _printHorizontalTableBorder();
    }

public:
    // ____________________________________________
    static void showTransferLogScreen()
    {
        _DrawScreenHeader("TRANSFER LOG SCREEN");
        _showTransferLog();
    }
};
