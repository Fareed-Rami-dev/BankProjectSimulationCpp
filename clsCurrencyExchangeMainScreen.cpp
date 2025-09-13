#include "clsCurrencyExchangeMainScreen.h"
#include "clsInputValidate.h";
#include "clsCurrenciesListScreen.h";
#include "clsFindCurrencyScreen.h";
#include "clsUpdateCurrencyRateScreen.h";
#include "clsCurrencyCalculatorScreen.h";
#include <iomanip>
short clsCurrencyExchangeMainScreen::ReadCurrenciesMainMenuOption()
{
    cout << setw(37) << left << "" << "Choose what do you want to do? [1 to 5]? ";
    short Choice = clsInputValidate::readNumberInRange<short>(1, 5,"Enter Number between 1 to 5?");
    return Choice;
}
void clsCurrencyExchangeMainScreen::_returnToCurrenciesMenu()
{
    cout << "\n\nPress any key to go back to Currencies Menue...";
    system("pause>0");
    ShowCurrenciesMenu();
}
void clsCurrencyExchangeMainScreen::_ShowCurrenciesListScreen()
{
    clsCurrenciesListScreen::showCurrenciesListScreen();
}
void clsCurrencyExchangeMainScreen::_ShowFindCurrencyScreen()
{
    clsFindCurrencyScreen::ShowFindCurrencyScreen();
}
void clsCurrencyExchangeMainScreen::_ShowUpdateCurrencyRateScreen()
{
    clsUpdateCurrencyRateScreen::ShowUpdateCurrencyRateScreen();
}
void clsCurrencyExchangeMainScreen::_ShowCurrencyCalculatorScreen()
{
    clsCurrencyCalculatorScreen::ShowCurrencyCalculatorScreen();
}
void clsCurrencyExchangeMainScreen::_PerformCurrenciesMainMenueOptions(enCurrenciesMainMenuOptions op)
{
    switch (op)
    {
    case enCurrenciesMainMenuOptions::eListCurrencies:
    {
        system("cls");
        _ShowCurrenciesListScreen();
        _returnToCurrenciesMenu();
        break;
    }
    case enCurrenciesMainMenuOptions::eFindCurrency:
    {
        system("cls");
        _ShowFindCurrencyScreen();
        _returnToCurrenciesMenu();
        break;
    }
    case enCurrenciesMainMenuOptions::eUpdateCurrencyRate:
    {
        system("cls");
        _ShowUpdateCurrencyRateScreen();
        _returnToCurrenciesMenu();
        break;
    }
    case enCurrenciesMainMenuOptions::eCurrencyCalculator:
    {
        system("cls");
        _ShowCurrencyCalculatorScreen();
        _returnToCurrenciesMenu();
        break;
    }
    case enCurrenciesMainMenuOptions::eMainMenu:
    {
        //do nothing here the main screen will handle it
    }

    }
}
void clsCurrencyExchangeMainScreen::ShowCurrenciesMenu()
{
    system("cls");
    _drawScreenHeader("    Currancy Exhange Main Screen");
    cout << setw(37) << left << "" << "===========================================\n";
    cout << setw(37) << left << "" << "\t\t  Currency Exhange Menue\n";
    cout << setw(37) << left << "" << "===========================================\n";
    cout << setw(37) << left << "" << "\t[1] List Currencies.\n";
    cout << setw(37) << left << "" << "\t[2] Find Currency.\n";
    cout << setw(37) << left << "" << "\t[3] Update Rate.\n";
    cout << setw(37) << left << "" << "\t[4] Currency Calculator.\n";
    cout << setw(37) << left << "" << "\t[5] Main Menue.\n";
    cout << setw(37) << left << "" << "===========================================\n";
    _PerformCurrenciesMainMenueOptions(static_cast<enCurrenciesMainMenuOptions>(ReadCurrenciesMainMenuOption()));
}