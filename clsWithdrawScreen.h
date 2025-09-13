#pragma once
#include "clsScreen.h";
#include "clsBankClient.h";
class clsWithdrawScreen : protected clsScreen
{
private:
	static void _printClient(clsBankClient);
	static string _ReadAccountNumber();
public:
	static void showWithdrawScreen();
};

