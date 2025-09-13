#pragma once
#include "clsBankClient.h";
#include "clsScreen.h";
class clsAddNewClientScreen: protected clsScreen
{
private:
	static void _ReadClientInfo(clsBankClient&);
	static void _PrintClient(clsBankClient);
public:
	static void showAddNewClientScreen();

};

