#pragma once
#include "clsScreen.h";
#include "clsBankClient.h";
class clsTransferScreen : protected clsScreen
{
private:
	static void _PrintClient(clsBankClient);
	static string _ReadAccountNumber();
	static float ReadAmount(clsBankClient);
public:
	static void ShowTransferScreen();
};

