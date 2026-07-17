#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include "clsPerson.h"
#include "clsString.h"
#include "clsPasswordHasher.h"

const string USERS_FILENAME = "Data/Users.txt";
const string USERS_SEP = "#//#";

class clsUser : public clsPerson
{

private:
    enum enMode
    {
        emptyMode = 0,
        updateMode,
        addNewMode,
    };
    enMode _mode;
    string _userName;
    string _password;
    int _permissions;
    bool _markedForDelete = false;

    // ____________________________________________
    static string _convertUserOjbectToLine(clsUser user, string USERS_sep = USERS_SEP)
    {
        string sUserRecord = "";
        sUserRecord += user.getFirstName() + USERS_sep;
        sUserRecord += user.getLastName() + USERS_sep;
        sUserRecord += user.getEmail() + USERS_sep;
        sUserRecord += user.getPhone() + USERS_sep;
        sUserRecord += user.getUserName() + USERS_sep;
        sUserRecord += user.getPassword() + USERS_sep;
        sUserRecord += to_string(user.getPermissions());
        return sUserRecord;
    }

    //____________________________________________
    static clsUser _convertLineToUserObject(string line, string USERS_sep = USERS_SEP)
    {
        // Split the user record line into USERS_separate fields using the USERS_separator.
        // Example line format:
        // FirstName#//#LastName#//#Email#//#Phone#//#UserName#//#Password#//#Permissions
        vector<string> vUserData = clsString::splitString(line, USERS_sep);

        // Create a user object from the extracted fields.
        // The object is in updateMode because it already exists in the users file.
        clsUser user = clsUser(enMode::updateMode, vUserData[0], vUserData[1], vUserData[2],
                               vUserData[3], vUserData[4], vUserData[5], stoi(vUserData[6]));

        // Return the filled user object.
        return user;
    }

    // ***************************************************************
    static void _saveUsersToDataFile(vector<clsUser> vUsers, string USERS_fileName = USERS_FILENAME)
    {
        // Open the users file in overwrite mode.
        fstream myFile;
        myFile.open(USERS_fileName, ios::out);

        string recordLine;

        if (myFile.is_open())
        {
            // Convert each user object to a file line and save it.
            for (clsUser &user : vUsers)
            {
                if (!user._markedForDelete)
                {
                    recordLine = _convertUserOjbectToLine(user);
                    myFile << recordLine << endl;
                }
            }

            myFile.close();
        }
    }

    // ***************************************************************
    static vector<clsUser> _loadUsersFromFile(string USERS_fileName = USERS_FILENAME)
    {
        // This vector will store all users loaded from the file.
        vector<clsUser> vUsers;

        // Open the users file in read mode.
        fstream myFile;
        myFile.open(USERS_fileName, ios::in);

        if (myFile.is_open())
        {
            string line;

            // Read each saved line and convert it into a clsUser object.
            while (getline(myFile, line))
            {
                clsUser user = _convertLineToUserObject(line);
                vUsers.push_back(user);
            }

            myFile.close();
        }

        // Return the loaded users list.
        return vUsers;
    }

    // ***************************************************************
    void _update()
    {
        vector<clsUser> vUsers = _loadUsersFromFile();

        for (auto it = vUsers.begin(); it != vUsers.end(); it++)
        {
            if ((*it).getUserName() == _userName)
            {
                (*it) = *this;
                break;
            }
        }
        _saveUsersToDataFile(vUsers);
    }

    // ***************************************************************
    void _addNew()
    {
        _addDataLineToFile(_convertUserOjbectToLine(*this));
    }

    void _addDataLineToFile(string dataLine)
    {

        fstream myFile;
        myFile.open(USERS_FILENAME, ios::out | ios::app);

        if (myFile.is_open())
        {
            myFile << dataLine << endl;
            myFile.close();
        }
    }

    // ***************************************************************

    // * * * * * * * * *
    // PUBLIC
    // * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * *
public:
    // ____________________________________________
    enum enSaveResult
    {
        failedEmptyObject = 0,
        saveSucceeded = 1,
        failedUsernameExist,

    };

    enum enPermissions
    {
        pFullAccess = -1,
        pListClients = 1,
        pAddNewClient = 2,
        pDeleteClient = 4,
        pUpdateClients = 8,
        pFindClient = 16,
        pTransactions = 32,
        pManageUsers = 64,
        pShowLoginRegisters = 128,

    };

    // Constructor
    clsUser(enMode mode, string firstName, string lastName,
            string email, string phone, string userName, string password, int permissions) : clsPerson(firstName, lastName, email, phone)
    {
        _mode = mode;
        _userName = userName;
        _password = password;
        _permissions = permissions;
    }

    // Getters
    string getUserName() const { return _userName; };
    string getPassword() const { return _password; };
    int getPermissions() const { return _permissions; };

    // Setters
    void setUserName(const string &userName) { _userName = userName; }
    void setPassword(const string &plainPassword)
    {
        _password = clsPasswordHasher::hashPassword(plainPassword);
    }
    void setPermissions(const int &permissions) { _permissions = permissions; }
    // _____________________________
    bool isEmpty() const { return _mode == enMode::emptyMode; }

    // _____________________________
    static bool isUserExist(const string userName)
    {
        clsUser user = find(userName);
        return (!user.isEmpty());
    }
    // _____________________________
    bool isMarkedForDelete() { return _markedForDelete; }

    // _________________________________
    static clsUser _getEmptyUserOjbect()
    {
        return clsUser(enMode::emptyMode, "", "", "", "", "", "", 0);
    }

    bool isPasswordCorrect(const string &plainPassword)
    {
        return clsPasswordHasher::verifyPassword(plainPassword, _password);
    }

    // ____________________________________________
    static clsUser find(const string &userName)
    {

        fstream myFile;
        myFile.open(USERS_FILENAME, ios::in); // read mode

        if (myFile.is_open())
        {
            string line;
            while (getline(myFile, line))
            {
                clsUser user = _convertLineToUserObject(line);
                if (user.getUserName() == userName)
                {
                    myFile.close();
                    return user;
                }
            }
            myFile.close();
        }
        return _getEmptyUserOjbect();
    }

    // ____________________________________________
    static clsUser find(const string &userName, const string &Password)
    {

        fstream myFile;
        myFile.open(USERS_FILENAME, ios::in); // read mode

        if (myFile.is_open())
        {
            string line;
            while (getline(myFile, line))
            {
                clsUser user = _convertLineToUserObject(line);
                if (user.getUserName() == userName && user.isPasswordCorrect(Password))
                {
                    myFile.close();
                    return user;
                }
            }
            myFile.close();
        }
        return _getEmptyUserOjbect();
    }

    // ____________________________________________
    bool Delete()
    {
        vector<clsUser> vUsers = _loadUsersFromFile();

        for (auto it = vUsers.begin(); it != vUsers.end(); ++it)
        {
            if ((*it).getUserName() == _userName)
            {
                (*it)._markedForDelete = true;
                _saveUsersToDataFile(vUsers);
                *this = _getEmptyUserOjbect();
                return true;
            }
        }
        return false;
    }

    // ************************************************
    enSaveResult save()
    {
        switch (_mode)
        {
        case enMode::emptyMode:
            return enSaveResult::failedEmptyObject;

        case enMode::addNewMode:
            if (clsUser::isUserExist(_userName))
                return enSaveResult::failedUsernameExist;
            _addNew();
            _mode = enMode::updateMode;
            return enSaveResult::saveSucceeded;

        case enMode::updateMode:
            _update();
            return enSaveResult::saveSucceeded;

        default:
            break;
        }
    }

    // ____________________________________________
    static clsUser getAddNewUserObject(string userName)
    {
        return clsUser(enMode::addNewMode, "", "", "", "", userName, "", 0);
    }

    // ____________________________________________
    static vector<clsUser> getUserList()
    {
        return _loadUsersFromFile();
    }

    bool checkAccessPermission(enPermissions permission) const
    {
        if (_permissions == enPermissions::pFullAccess)
            return true;

        return (_permissions & permission) == permission;
    }
};
