#pragma once
#include "clsScreen.h";
#include "clsCurrency.h";
class clsCurrenciesListScreen : protected clsScreen
{
private:
	static void PrintCurrencyRecordLine(clsCurrency);
public:
	static void showCurrenciesListScreen();

};

