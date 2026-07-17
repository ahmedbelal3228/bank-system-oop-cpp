#include <filesystem>
#include <iostream>
#include "clsMainScreen.h"
#include "clsLogin.h"
#include "clsPasswordHasher.h"

// ____________________________________________
static void _clearScreen()
{
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

int main()
{

    // string hashedPass = clsPasswordHasher::hashPassword("1234");

    // if (hashedPass.empty())
    // {
    //     cout << "Failed!\n";
    //     return -1;
    // }

    // cout << "Done!\n";

    // cout << "hashed pass : " << hashedPass << endl;

    // cout << clsPasswordHasher::verifyPassword("1224", hashedPass) << endl;
    // cout << clsPasswordHasher::hashPassword("1224") << endl;

    while (true)
    {

        if (!clsLogin::loginScreen())
            break;
    }

    return 0;
};