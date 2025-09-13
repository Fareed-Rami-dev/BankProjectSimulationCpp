#pragma once
#include "clsScreen.h";
#include "clsUser.h";
class clsDeleteUserScreen : protected clsScreen
{
	static void _PrintUser(clsUser);
public:
	static void ShowDeleteUserScreen();
};

