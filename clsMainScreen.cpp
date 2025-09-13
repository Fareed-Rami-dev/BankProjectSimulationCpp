#include "clsMainScreen.h"
#include "clsInputValidate.h";
#include "clsClientListScreen.h";
#include "clsAddNewClientScreen.h";
#include "clsUpdateClientScreen.h";
#include "clsFindClientScreen.h";
#include "clsDeleteClientScreen.h";
#include "clsTransactionsScreen.h";
#include "clsManageUsersScreen.h";
#include "clsCurrencyExchangeMainScreen.h";
#include "Global.h";
#include <iomanip>
#include <thread>
#include <chrono>
void clsMainScreen::showMainMenuScreen()
{
	system("cls");
	clsScreen::_drawScreenHeader("\t\tMain Screen");
	cout<<setw(37)<<left<<""<<  "===========================================\n";
	cout << setw(37) << left << "" << "\t\tMain Menu\n";
    cout << setw(37) << left << "" << "===========================================\n";
    cout << setw(37) << left << "" << "\t[1] Show Client List.\n";
    cout << setw(37) << left << "" << "\t[2] Add New Client.\n";
    cout << setw(37) << left << "" << "\t[3] Delete Client.\n";
    cout << setw(37) << left << "" << "\t[4] Update Client Info.\n";
    cout << setw(37) << left << "" << "\t[5] Find Client.\n";
    cout << setw(37) << left << "" << "\t[6] Transactions.\n";
    cout << setw(37) << left << "" << "\t[7] Manage Users.\n";
    cout << setw(37) << left << "" << "\t[8] Login Register.\n";
    cout << setw(37) << left << "" << "\t[9] Currency Exchange\n";
    cout << setw(37) << left << "" << "\t[10] Logout.\n";
    cout << setw(37) << left << "" << "===========================================\n";
    short num;
    _PerformMainMenuOption(static_cast<enMainScreenOptions>
        (clsInputValidate::readNumberInRange(1, 10, "Choose Option From 1 to 10 inclusive")));

}
void clsMainScreen::_PerformMainMenuOption(enMainScreenOptions option)
{
    switch (option)
    {
    case enMainScreenOptions::eAddNewClient:
    {
        system("cls");
        _ShowAddNewClientScreen();
        _ReturnToMainMenuScreen();
        break;
    }
    case enMainScreenOptions::eDeleteClient:
    {
        system("cls");
        _ShowDeleteClientScreen();
        _ReturnToMainMenuScreen();
        break;
    }
    case enMainScreenOptions::eFindClient:
    {
        system("cls");
        _ShowFindClientScreen();
        _ReturnToMainMenuScreen();
        break;
    }
    case enMainScreenOptions::eListClients:
    {
        system("cls");
        _ShowAllClientsScreen();
        _ReturnToMainMenuScreen();
        break;
    }
    case enMainScreenOptions::eManageUsers:
    {
        system("cls");
        _ShowManageUsersMenuScreen();
        _ReturnToMainMenuScreen();
        break;
    }
    case enMainScreenOptions::eShowTransactionsMenu:
    {
        system("cls");
        _ShowTransactionsMenuScreen();
        _ReturnToMainMenuScreen();
        break;
    }
    case enMainScreenOptions::eUpdateClient:
    {
        system("cls");
        _ShowUpdateClientScreen();
        _ReturnToMainMenuScreen();
        break;
    }
    case enMainScreenOptions::eExit:
    {
        system("cls");
        _Logout();
        break;
    }
    case enMainScreenOptions::eLoginRegister:
    {
        system("cls");
        _ShowLoginRegisterScreen();
        _ReturnToMainMenuScreen();
        break;
    }
    case enMainScreenOptions::eCurrencyExchange:
    {
        system("cls");
        _ShowCurrencyExchangeMainScreen();
        _ReturnToMainMenuScreen();
        break;
    }
    default:
    {
        throw std::invalid_argument("Invalid Paramter Sent\n");
    }
    }
}
void clsMainScreen::_ReturnToMainMenuScreen()
{
    cout << setw(37) << left << "\n\tPress any key to return to Main Menu Screen\n";
    system("pause>0");
    clsMainScreen::showMainMenuScreen();
}
void clsMainScreen::_ShowAllClientsScreen()
{
    clsClientListScreen::showClientsList();
}

void clsMainScreen::_ShowAddNewClientScreen()
{
    clsAddNewClientScreen::showAddNewClientScreen();
}

void clsMainScreen::_ShowDeleteClientScreen()
{
    clsDeleteClientScreen::showDeleteClientScreen();
}

void clsMainScreen::_ShowUpdateClientScreen()
{
    clsUpdateClientScreen::showUpdateClientScreen();
}

void clsMainScreen::_ShowFindClientScreen()
{
    clsFindClientScreen::ShowFindClientScreen();
}

void clsMainScreen::_ShowTransactionsMenuScreen()
{
    clsTransactionsScreen::showTransactionsMenu();
}

void clsMainScreen::_ShowManageUsersMenuScreen()
{
    clsManageUsersScreen::showManageUsersMenu();
}
void clsMainScreen::_Logout()
{
    currentUser = new clsUser(clsUser::Find(" ", " "));
}
void clsMainScreen::_ShowLoginRegisterScreen()
{
    clsLoginRegisterScreen::showLoginRegisterScreen();
}
void clsMainScreen::_ShowCurrencyExchangeMainScreen()
{
    clsCurrencyExchangeMainScreen::ShowCurrenciesMenu();
}