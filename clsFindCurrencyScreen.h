#pragma once
#include "clsScreen.h";
#include "clsCurrency.h";
class clsFindCurrencyScreen : protected clsScreen
{
private:
	static void _PrintCurrency(clsCurrency);
	static void _ShowResults(clsCurrency);
public:
	static void ShowFindCurrencyScreen();
};

