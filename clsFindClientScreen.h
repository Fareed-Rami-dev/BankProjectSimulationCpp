#pragma once
#include "clsScreen.h";
#include "clsBankClient.h";
class clsFindClientScreen: protected clsScreen
{
private:
	static void _PrintClient(clsBankClient);
public:
	static void ShowFindClientScreen();
};

