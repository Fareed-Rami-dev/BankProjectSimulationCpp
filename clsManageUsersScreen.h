#pragma once
#include "clsScreen.h";
#include "clsBankClient.h";
class clsManageUsersScreen : protected clsScreen
{
private:
	enum enManageUsersMenuOptions
	{
		eListUsers=1,eAddNewUser=2,
		eDeleteUser=3,eUpdateUser=4,
		eFindUser=5,eMainMenu=6
	};

	static void _returnToManagerUsersMenuScreen();
	static void _showListUsersScreen();
	static void _showAddNewUserScreen();
	static void _showDeleteUserScreen();
	static void _showUpdateUserScreen();
	static void _showFindUserScreen();
	static void _performManageUserMenuOption(enManageUsersMenuOptions);
public:
	static short readManageUsersMenuOption();
	static void showManageUsersMenu();
};

