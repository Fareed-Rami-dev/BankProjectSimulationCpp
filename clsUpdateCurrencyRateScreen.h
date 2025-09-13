#pragma once
#include "clsScreen.h";
#include "clsCurrency.h";
class clsUpdateCurrencyRateScreen : protected clsScreen
{
private:
	static float _ReadRate();
	static void _PrintCurrency(clsCurrency);
public:
	static void ShowUpdateCurrencyRateScreen();
};

