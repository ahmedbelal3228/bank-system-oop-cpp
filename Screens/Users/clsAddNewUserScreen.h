#pragma once
#include <iostream>
#include <iomanip>
#include <string>
#include "clsScreen.h"
#include "clsUser.h"
#include "clsInputValidation.h"

using namespace std;

class clsAddNewUserScreen : protected clsScreen
{

private:
    // ____________________________________________
    static void _readUserInfo(clsUser &user)
    {
        user.setFirstName(clsInputValidation::readString("Enter First Name: "));
        user.setLastName(clsInputValidation::readString("Enter Last Name: "));
        user.setPassword(clsInputValidation::readString("Enter Password: "));
        user.setEmail(clsInputValidation::readString("Enter Email: "));
        user.setPhone(clsInputValidation::readString("Enter Phone: "));
        user.setPermissions(_readPermissions());
    }

    // ____________________________________________
    static void _printUser(const clsUser &user)
    {
        cout << "\nUser Card:";
        cout << "\n_______________________________";
        cout << "\nFirst Name  : " << user.getFirstName();
        cout << "\nLast Name   : " << user.getLastName();
        cout << "\nFull Name   : " << user.fullName();
        cout << "\nEmail       : " << user.getEmail();
        cout << "\nPhone       : " << user.getPhone();
        cout << "\nUser Name   : " << user.getUserName();
        cout << "\nPermissions : " << user.getPermissions();
        cout << "\n_______________________________\n";
    }

    static int _readPermissions()
    {
        // Starts with no permissions
        int permissions = 0;

        // Helper struct: connects the displayed permission name
        // with the real permission value from clsUser::enPermissions.
        struct stPermissionOption
        {
            string name;
            clsUser::enPermissions permission;
        };

        // If the admin gives full access, we do not need to ask about the other permissions
        if (clsInputValidation::isSure("Do you want to give full access? (y/n): "))
            return clsUser::enPermissions::pFullAccess;

        // Permission options shown to the admin.
        // To add a new permission later, add only one new item here.
        stPermissionOption permissionOptions[]{
            {"List Clients", clsUser::pListClients},
            {"Add New Client", clsUser::pAddNewClient},
            {"Delete Client", clsUser::pDeleteClient},
            {"Update Client", clsUser::pUpdateClients},
            {"Find Client", clsUser::pFindClient},
            {"Transactions", clsUser::pTransactions},
            {"Manage Users", clsUser::pManageUsers},
            {"Show Login Registers", clsUser::pShowLoginRegisters},
        };

        bool yes;

        // Ask about each permission in the array.
        for (stPermissionOption &per : permissionOptions)
        {
            yes = clsInputValidation::isSure("Give " + per.name + " permission ? (y/n): ");

            if (yes)
                // |= turns ON this permission bit without removing old permissions.
                permissions |= per.permission;
        }

        // Return the final permission number to be saved in the user object.
        return permissions;
    }
    // ____________________________________________
    static void _addNewUser()
    {
        string userName = clsInputValidation::readString("Enter username: ");
        while (clsUser::isUserExist(userName))
        {
            cout << "Username [ " << userName << "] already exists. Please enter a different one.\n";
            userName = clsInputValidation::readString("Enter username: ");
        }
        clsUser newUser = clsUser::getAddNewUserObject(userName);

        _readUserInfo(newUser);

        clsUser::enSaveResult saveResult = newUser.save();

        switch (saveResult)
        {
        case clsUser::enSaveResult::saveSucceeded:
            cout << "___________________________________\n";
            cout << "User added successfully.\n";
            _printUser(newUser);
            break;

        case clsUser::enSaveResult::failedEmptyObject:
        {
            cout << "\nError User was not saved because it's Empty";
            break;
        }
        case clsUser::enSaveResult::failedUsernameExist:
        {
            cout << "\nError! UserName [" << userName << "] is used!\n";
            break;

        default:
            break;
        }
        }
    }

public:
    static void addNewUserScreen()
    {

        _DrawScreenHeader("ADD NEW USER SCREEN");
        _addNewUser();
    };
};