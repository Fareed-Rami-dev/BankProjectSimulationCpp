#pragma once
#include "clsScreen.h";
#include "clsBankClient.h";
class clsTotalBalancesScreen : protected clsScreen
{
private:
	static void printClientRecordBalanceLine(clsBankClient);

public:
	static void showTotalBalances();
};

