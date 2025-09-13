#pragma once
#include "clsScreen.h";
#include "clsCurrency.h";
class clsCurrencyCalculatorScreen : protected clsScreen
{
private:
	static float _ReadAmount();
	static clsCurrency _GetCurrency(string);
	static void _PrintCurrencyCard(clsCurrency, string = "Currency Card");
	static void _PrintCalculationsResults(float, clsCurrency, clsCurrency);
public:
	static void ShowCurrencyCalculatorScreen();
	
};

