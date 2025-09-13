#include "clsFindCurrencyScreen.h"
#include "clsInputValidate.h";
void clsFindCurrencyScreen::_PrintCurrency(clsCurrency Currency)
{
    cout << "\nCurrency Card:\n";
    cout << "_____________________________\n";
    cout << "\nCountry    : " << Currency.getCountry();
    cout << "\nCode       : " << Currency.getCurrencyCode();
    cout << "\nName       : " << Currency.getCurrencyName();
    cout << "\nRate(1$) = : " << Currency.getRate();
    cout << "\n_____________________________\n";
}
void clsFindCurrencyScreen::_ShowResults(clsCurrency Currency)
{
    if (!Currency.isEmpty())
    {
        cout << "\nCurrency Found\n";
        _PrintCurrency(Currency);
    }
    else
    {
        cout << "Currency was not found\n";
    }
}
void clsFindCurrencyScreen::ShowFindCurrencyScreen()
{
    _drawScreenHeader("\t  Find Currency Screen");
    short choice = 0;
    choice = clsInputValidate::readNumberInRange<short>(1, 2, "\nFind By: [1] Code or [2] Country?\n");
    if (choice == 1)
    {
        string currencyCode;
        currencyCode = clsInputValidate::readString("Enter Currency Code\n");
        clsCurrency c= clsCurrency::FindByCode(currencyCode);
        _ShowResults(c);
    }
    else if (choice == 2)
    {
        string Country;
        Country = clsInputValidate::readString("Please enter country name\n");
        clsCurrency c = clsCurrency::FindByCountry(Country);
        _ShowResults(c);
    }

}