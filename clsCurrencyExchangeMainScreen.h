#pragma once
#include "clsScreen.h";
class clsCurrencyExchangeMainScreen : protected clsScreen 
{
private:
	enum enCurrenciesMainMenuOptions
	{
		eListCurrencies = 1, eFindCurrency = 2, eUpdateCurrencyRate = 3,
		eCurrencyCalculator = 4, eMainMenu = 5
	};
	static short ReadCurrenciesMainMenuOption();
	static void _returnToCurrenciesMenu();
	static void _ShowCurrenciesListScreen();
	static void _ShowFindCurrencyScreen();
	static void _ShowUpdateCurrencyRateScreen();
	static void _ShowCurrencyCalculatorScreen();
	static void _PerformCurrenciesMainMenueOptions(enCurrenciesMainMenuOptions);
public:
	static void ShowCurrenciesMenu();
};

