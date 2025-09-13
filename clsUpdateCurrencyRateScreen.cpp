#include "clsUpdateCurrencyRateScreen.h"
float clsUpdateCurrencyRateScreen::_ReadRate()
{
	float NewRate;
	NewRate = clsInputValidate::readPositiveNumber<float>("Please enter new rate (must be positive)\n");
	return NewRate;
}
void clsUpdateCurrencyRateScreen::_PrintCurrency(clsCurrency Currency)
{
    cout << "\nCurrency Card:\n";
    cout << "_____________________________\n";
    cout << "\nCountry    : " << Currency.getCountry();
    cout << "\nCode       : " << Currency.getCurrencyCode();
    cout << "\nName       : " << Currency.getCurrencyName();
    cout << "\nRate(1$) = : " << Currency.getRate();
    cout << "\n_____________________________\n";
}
void clsUpdateCurrencyRateScreen::ShowUpdateCurrencyRateScreen()
{
    _drawScreenHeader("\tUpdate Currency Screen\n");
    string currencyCode = "";
    currencyCode = clsInputValidate::readString("Please enter currency code\n");
    while (!(clsCurrency::DoesCurrencyExist(currencyCode)))
    {
        currencyCode = clsInputValidate::readString("Currency is not found, choose another one\n");
    }
    clsCurrency c = clsCurrency::FindByCode(currencyCode);
    _PrintCurrency(c);
    char choice = 'n';
    choice = clsInputValidate::readOneCharacter("Are you sure you want to update the rate of this currency? y/n\n");
    if (choice == 'y')
    {
        cout << "\n\nUpdate Currency Rate:";
        cout << "\n____________________\n";
        c.UpdateRate(_ReadRate());
        cout << "\nCurrency Rate Updated Successfully\n";
        _PrintCurrency(c);
    }

}