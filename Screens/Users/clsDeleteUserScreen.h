#include <iostream>
#include <iomanip>
#include <string>
#include "clsScreen.h"
#include "clsUser.h"
#include "clsInputValidation.h"

using namespace std;

class clsDeleteUserScreen : protected clsScreen

{
private:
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
        cout << "\nPassword    : " << user.getPassword();
        cout << "\nPermissions : " << user.getPermissions();
        cout << "\n_______________________________\n";
    }

    static void _deleteUser()
    {

        // get the username
        string username = clsInputValidation::readString("Enter username: ");

        // check if the there is a user with this username
        while (!clsUser::isUserExist(username))
        {
            cout << "\nUser: [" << username << "] not found!. Please try again.\n";
            username = clsInputValidation::readString("Enter username: ");
        }
        // find the user
        clsUser user = clsUser::find(username);
        // _printUser(user);
        user.print();

        bool sure = clsInputValidation::isSure("Are you sure you want to delete this user? (y/n): ");
        // delete the user
        if (sure)
        {

            bool isDeleted = user.Delete();
            if (isDeleted)

            {
                cout << "User [" << username << "] has deleted successfully.\n";
                _printUser(user);
            }
            else
                cout << "\nError Client Was not Deleted.\n";
        }
    }

public:
    static void deleteUserScreen()
    {
        _DrawScreenHeader("DELETE USER SCREEN.");
        _deleteUser();
    }
};