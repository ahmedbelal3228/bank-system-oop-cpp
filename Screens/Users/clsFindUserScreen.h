#include <iostream>
#include <iomanip>
#include <string>
#include "clsScreen.h"
#include "clsUser.h"
#include "clsInputValidation.h"

class clsFindUserScreen : protected clsScreen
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

    static void _findUser()
    {

        string username = clsInputValidation::readString("Enter username: ");
        while (!clsUser::isUserExist(username))
        {
            cout << "\nUser: [" << username << "] not found!. Please try again.\n";
            username = clsInputValidation::readString("Enter username: ");
        }

        clsUser user = clsUser::find(username);

        if (!user.isEmpty())
        {
            cout << "User found :)\n";
        }
        else
            cout << "User not found!\n";

        _printUser(user);
    }

public:
    static void findUserScree()
    {
        _DrawScreenHeader("FIND USER SCREEN");
        _findUser();
    }
};