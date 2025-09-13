#pragma once
#include "clsScreen.h";
#include "clsBankClient.h";
class clsUpdateClientScreen : protected clsScreen
{
private:
	static void _PrintClient(clsBankClient);
	static void ReadClientInfo(clsBankClient&);

public:
	static void showUpdateClientScreen();
};

