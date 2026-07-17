#pragma once
#include <iostream>
#include <iomanip>
#include <string>
#include "clsScreen.h"
#include "clsBankClient.h"
#include "global.h"
#include "clsDate.h"
using namespace std;

const string LOGIN_FILE_NAME = "Data/LoginRegister.txt";
const string LOGIN_SEP = "#//#";

class clsLoginRegister
{

private:
    string date;
    string time;
    string username;
    string password;
    string permissions;

    clsLoginRegister()
    {
        clsDate currentDate;
        this->date = currentDate.dateToString();
        this->time = clsDate::getCurrentTime();
        this->username = currentUser.getUserName();
        this->password = currentUser.getPassword();
        this->permissions = to_string(currentUser.getPermissions());
    }

    // convert each login to a string record
    static string _convertUserToLoginToLine(string separator = LOGIN_SEP)
    {
        clsLoginRegister loginRegister;
        string currentUserLine = "";
        currentUserLine += loginRegister.date + separator;
        currentUserLine += loginRegister.time + separator;
        currentUserLine += loginRegister.username + separator;
        currentUserLine += loginRegister.password + separator;
        currentUserLine += loginRegister.permissions;
        return currentUserLine;
    }

    // Add the current login record to the login file
    static void _registerLogin()
    {
        fstream myFile;
        myFile.open(LOGIN_FILE_NAME, ios::out | ios::app);
        if (myFile.is_open())
        {
            myFile << _convertUserToLoginToLine() << endl;
            myFile.close();
        }
    };

    // ____________________________________________
    static clsLoginRegister _convertLineToLoginRegisterObject(string line, string separator = LOGIN_SEP)
    {
        vector<string> stVLoginRegisters;
        stVLoginRegisters = clsString::splitString(line, separator);
        return clsLoginRegister(stVLoginRegisters[0], stVLoginRegisters[1], stVLoginRegisters[2], stVLoginRegisters[3], stVLoginRegisters[4]);
    }

    // ____________________________________________
    static vector<clsLoginRegister> _loadLoginRegistersFromFile(string fileName = LOGIN_FILE_NAME, const string &separator = LOGIN_SEP)
    {
        vector<clsLoginRegister> vLoginRegisters;
        fstream myFile;
        myFile.open(fileName, ios::in); // read mode

        if (myFile.is_open())
        {
            string line;
            while (getline(myFile, line))
            {
                clsLoginRegister loginRegister = _convertLineToLoginRegisterObject(line);
                vLoginRegisters.push_back(loginRegister);
            }

            myFile.close();
        }

        return vLoginRegisters;
    }



    // ================================================================================================================
public:
    // Constructor
    clsLoginRegister(string date, string time, string username, string password, string permissions)
    {
        this->date = date;
        this->time = time;
        this->username = username;
        this->password = password;
        this->permissions = permissions;
    }

    // Getters
    // ____________________________________________
    const string &getDate() const { return date; }
    const string &getTime() const { return time; }
    const string &getUsername() const { return username; }
    const string &getPassword() const { return password; }
    const string &getPermissions() const { return permissions; }
    // ____________________________________________

    // ____________________________________________
    static vector<clsLoginRegister> getLoginRegisters()
    {
        return _loadLoginRegistersFromFile();
    }

    // ____________________________________________
    static void addLoginRegister()
    {
        _registerLogin();
    }
};