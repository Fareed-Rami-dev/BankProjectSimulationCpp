#pragma once
#include "clsScreen.h";
#include "clsUser.h";
class clsFindUserScreen : protected clsScreen
{
private:
	static void _PrintUser(clsUser);
public:
	static void ShowFindUserScreen();
};

