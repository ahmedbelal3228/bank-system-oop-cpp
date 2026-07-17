
#include <iostream>
#include <iomanip>
#include <string>
#include "clsScreen.h"
#include "clsUser.h"
#include "clsInputValidation.h"

using namespace std;

class clsUpdateUserScreen : protected clsScreen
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

    // ____________________________________________
    static void _printUser(const clsUser &user)
    {
        cout << "\n_______________________________";
        cout << "\nUser Card:";
        cout << "\n_______________________________";
        cout << "\nFirst Name  : " << user.getFirstName();
        cout << "\nLast Name   : " << user.getLastName();
        cout << "\nFull Name   : " << user.fullName();
        cout << "\nEmail       : " << user.getEmail();
        cout << "\nPhone       : " << user.getPhone();
        cout << "\nUser Name   : " << user.getUserName();
        cout << "\nPassword    : " << user.getPassword();
        cout << "\nPermissions : " << user.getPermissions();
        cout << "\n_______________________________\n";
    }

    // ____________________________________________
    static void _updateUser()
    {

        string username = clsInputValidation::readString("Enter user name: ");
        while (!clsUser::isUserExist(username))
        {
            cout << "\nUser: [" << username << "] not found!. Please try again.\n";
            username = clsInputValidation::readString("Enter username: ");
        }

        clsUser user = clsUser::find(username);
        _printUser(user);

        _readUserInfo(user);

        clsUser::enSaveResult saveResult = user.save();

        switch (saveResult)
        {
        case clsUser::enSaveResult::saveSucceeded:
            _clearScreen();
            cout << "\nUser has been updated successfully :)\n";
            _printUser(user);
            break;

        case clsUser::enSaveResult::failedEmptyObject:
        {
            cout << "\nError User was not saved because it's Empty";
            break;
        }
        case clsUser::enSaveResult::failedUsernameExist:
        {
            cout << "\nError! UserName [" << username << "] is used!\n";
            break;

        default:
            break;
        }
        }
    }

public:
    static void updateUserScreen()
    {
        _DrawScreenHeader("FIND USER SCREEN");
        _updateUser();
    }
};