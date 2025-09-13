#include "clsCurrencyCalculatorScreen.h"
#include "clsInputValidate.h";
float clsCurrencyCalculatorScreen::_ReadAmount()
{
	float n;
	n = clsInputValidate::readPositiveNumber<float>("Enter amount to exchange >0\n");
	return n;
}
clsCurrency clsCurrencyCalculatorScreen::_GetCurrency(string message)
{
	string currencyCode;
	currencyCode = clsInputValidate::readString(message);
	while (!(clsCurrency::DoesCurrencyExist(currencyCode)))
	{
		currencyCode = clsInputValidate::readString("Currency is not found.. choose another one\n");
	}
	clsCurrency c = clsCurrency::FindByCode(currencyCode);
	return c;
}
void clsCurrencyCalculatorScreen::_PrintCurrencyCard(clsCurrency Currency, string title)
{
	cout << "\n" << title << "\n";
	cout << "_____________________________\n";
	cout << "\nCountry       : " << Currency.getCountry();
	cout << "\nCode          : " << Currency.getCurrencyCode();
	cout << "\nName          : " << Currency.getCurrencyName();
	cout << "\nRate(1$) =    : " << Currency.getRate();
	cout << "\n_____________________________\n\n";
}
void clsCurrencyCalculatorScreen::_PrintCalculationsResults(float amount, clsCurrency C1, clsCurrency C2)
{
	_PrintCurrencyCard(C1, "Convert From");
	float amountInUSD = C1.ConvertToUSD(amount);
	cout << amount << " " << C1.getCurrencyCode()
		<< " = " << amountInUSD << " USD\n";
	string m = C2.getCurrencyCode();
	clsString::upperCaseAllEnglishLettersInAGivenString(m);
	if (m == "USD")
	{
		return;
	}
	else
	{
		cout << "\nConverting From USD to:\n";
		_PrintCurrencyCard(C2, "To:");
		float amountInCurrency2 = C1.ConvertToOtherCurrency(amount, C2);
		cout << amount << " " << C1.getCurrencyCode()
			<< " = " << amountInCurrency2 << " " << C2.getCurrencyCode();
	}
}
void clsCurrencyCalculatorScreen::ShowCurrencyCalculatorScreen()
{
	char continueStatus = 'y';
	while (tolower(continueStatus) == 'y')
	{
		system("cls");
		_drawScreenHeader("\tUpdate Currency Screen");
		clsCurrency CurrencyFrom = _GetCurrency("\nPlease enter Currency 1 Code: ");
		clsCurrency CurrencyTo = _GetCurrency("\nPlease Enter Currency 2 Code");
		float amount = _ReadAmount();
		_PrintCalculationsResults(amount, CurrencyFrom, CurrencyTo);
		continueStatus = clsInputValidate::readOneCharacter("\n\nDo you want to perform another calculation? y/n\n");
	}
}