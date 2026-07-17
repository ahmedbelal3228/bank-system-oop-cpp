#pragma once
#include <iostream>
#include <cstdlib>
#include "clsScreen.h"
#include "clsMainScreen.h"
#include "clsUtilL.h"
#include "clsUsersListScreen.h"
#include "clsAddNewUserScreen.h"
#include "clsDeleteUserScreen.h"
#include "clsUpdateUserScreen.h"
#include "clsFindUserScreen.h"

class clsUsersMainScreen : protected clsScreen
{

private:
    enum enUsersMenuOption
    {
        listUsers = 1,
        addNewUser = 2,
        deleteUser = 3,
        updateUser = 4,
        findUser = 5,
        mainMenu = 6
    };

    static void _showUsersMenuOptions()
    {
        _clearScreen();
        _DrawScreenHeader("MANAGE USERS SCREEN.");

        cout << "\n===========================================\n";
        cout << "\tManage Users Menu\n";
        cout << "===========================================\n";
        cout << "\t[1] List Users.\n";
        cout << "\t[2] Add New User.\n";
        cout << "\t[3] Delete User.\n";
        cout << "\t[4] Update User.\n";
        cout << "\t[5] Find User.\n";
        cout << "\t[6] Main Menu.\n";
        cout << "===========================================\n";
    }

    // ____________________________________________
    static void _handleUsersMenuOption(enUsersMenuOption enUsersOption)
    {
        switch (enUsersOption)
        {

        case enUsersMenuOption::listUsers:
            _clearScreen();
            _showListUsersScreen();
            _goBackToUsersMenu();
            break;

        case enUsersMenuOption::addNewUser:
            _clearScreen();
            _showAddNewUserScreen();
            _goBackToUsersMenu();
            break;

        case enUsersMenuOption::deleteUser:
            _clearScreen();
            _showDeleteUserScreen();
            _goBackToUsersMenu();
            break;

        case enUsersMenuOption::updateUser:
            _clearScreen();
            _showUpdateUserScreen();
            _goBackToUsersMenu();
            break;

        case enUsersMenuOption::findUser:
            _clearScreen();
            _showFindUserScreen();
            _goBackToUsersMenu();
            break;

        case enUsersMenuOption::mainMenu:
            _clearScreen();
            return;

        default:
            break;
        }
    }

    // ____________________________________________
    static void _showListUsersScreen()
    {
        clsUsersListScreen::showUserListScreen();
    }

    // ____________________________________________
    static void _showAddNewUserScreen()
    {
        clsAddNewUserScreen::addNewUserScreen();
    }

    // ____________________________________________
    static void _showDeleteUserScreen()
    {
        clsDeleteUserScreen::deleteUserScreen();
    }

    // ____________________________________________
    static void _showUpdateUserScreen()
    {
        clsUpdateUserScreen::updateUserScreen();
    }

    // ____________________________________________
    static void _showFindUserScreen()
    {
        clsFindUserScreen::findUserScree();
    }

    // ____________________________________________
    static void _goBackToUsersMenu()
    {
        cout << "\n\n=================================================\n";
        cout << "Press any key to return to the Manage Users Menu...";
        cout << "\n=================================================\n";
        cin.get();
        launchUsersMenuScreen();
    }

    static short _readUsersMenuOption()
    {
        short firstOption = static_cast<short>(enUsersMenuOption::listUsers);
        short lastOption = static_cast<short>(enUsersMenuOption::mainMenu);
        string message = "Enter your choice: [1-" + to_string(lastOption) + "]: ";
        short userChoice = clsInputValidation::readShortNumBetween(message, firstOption, lastOption);
        return userChoice;
    }

public:
    // ____________________________________________
    static void launchUsersMenuScreen()
    {

        // Stop this screen if the current user does not have permission.
        if (!checkAccessRights(clsUser::pManageUsers))
        {
            return;
        }

        _showUsersMenuOptions();
        enUsersMenuOption enUserChoice = static_cast<enUsersMenuOption>(_readUsersMenuOption());
        _handleUsersMenuOption(enUserChoice);
    }
};