#pragma once
#include "clsScreen.h";
#include "clsBankClient.h";
class clsDeleteClientScreen: protected clsScreen
{
private:
	static void _PrintClient(clsBankClient);
public:
	static void showDeleteClientScreen();

};

