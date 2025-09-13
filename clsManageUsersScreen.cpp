#include "clsManageUsersScreen.h"
#include "clsInputValidate.h";
#include "clsListUsersScreen.h";
#include "clsAddNewUserScreen.h";
#include  "clsDeleteUserScreen.h";
#include "clsUpdateUserScreen.h";
#include "clsFindUserScreen.h";
#include <iomanip>
short clsManageUsersScreen::readManageUsersMenuOption()
{
	cout << setw(37) << left << " " << "Choose what you want to do? [1 to 6]?\n";
	short choice = clsInputValidate::readNumberInRange<short>(1, 6, "Enter numbner between 1 to 6");
	return choice;
}
void clsManageUsersScreen::_returnToManagerUsersMenuScreen()
{
	cout << "\n\nPress any key to go back to manage users menu\n";
	system("pause>0");
	showManageUsersMenu();
}
void clsManageUsersScreen::_showListUsersScreen()
{
	clsListUsersScreen::showUsersList();
}
void clsManageUsersScreen::_showAddNewUserScreen()
{
	clsAddNewUserScreen::showAddNewUserScreen();
}
void clsManageUsersScreen::_showUpdateUserScreen()
{
	clsUpdateUserScreen::showUpdateUserScreen();
}
void clsManageUsersScreen::_showFindUserScreen()
{
	clsFindUserScreen::ShowFindUserScreen();
}
void clsManageUsersScreen::_showDeleteUserScreen()
{
	clsDeleteUserScreen::ShowDeleteUserScreen();
}
void clsManageUsersScreen::_performManageUserMenuOption(enManageUsersMenuOptions choice)
{
	switch (choice)
	{
	case enManageUsersMenuOptions::eListUsers:
	{
		system("cls");
		_showListUsersScreen();
		_returnToManagerUsersMenuScreen();
		break;
	}
	case enManageUsersMenuOptions::eDeleteUser:
	{
		system("cls");
		_showDeleteUserScreen();
		_returnToManagerUsersMenuScreen();
		break;
	}
	case enManageUsersMenuOptions::eFindUser:
	{
		system("cls");
		_showFindUserScreen();
		_returnToManagerUsersMenuScreen();
		break;
	}
	case enManageUsersMenuOptions::eAddNewUser:
	{
		system("cls");
		_showAddNewUserScreen();
		_returnToManagerUsersMenuScreen();
		break;
	}
	case enManageUsersMenuOptions::eUpdateUser:
	{
		system("cls");
		_showUpdateUserScreen();
		_returnToManagerUsersMenuScreen();
		break;
	}
	case enManageUsersMenuOptions::eMainMenu:
	{
		// automatically handeled by main screen
		// returns after to the caller function
	}

	}
}
void clsManageUsersScreen::showManageUsersMenu()
{
	if (!checkAccessRight(clsUser::enPermissions::pManageUsers))
	{
		return;
	}
	system("cls");
	_drawScreenHeader("\t Manage Users Screen");
	cout << setw(37) << left << "" << "===========================================\n";
	cout << setw(37) << left << "" << "\t\t  Manage Users Menue\n";
	cout << setw(37) << left << "" << "===========================================\n";
	cout << setw(37) << left << "" << "\t[1] List Users.\n";
	cout << setw(37) << left << "" << "\t[2] Add New User.\n";
	cout << setw(37) << left << "" << "\t[3] Delete User.\n";
	cout << setw(37) << left << "" << "\t[4] Update User.\n";
	cout << setw(37) << left << "" << "\t[5] Find User.\n";
	cout << setw(37) << left << "" << "\t[6] Main Menue.\n";
	cout << setw(37) << left << "" << "===========================================\n";
	_performManageUserMenuOption(static_cast<enManageUsersMenuOptions>(readManageUsersMenuOption()));
}