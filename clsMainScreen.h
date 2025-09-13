#pragma once
#include "clsScreen.h";
#include "clsLoginRegisterScreen.h";
class clsMainScreen: protected clsScreen
{
private:
	enum enMainScreenOptions
	{
		eListClients = 1, eAddNewClient = 2, eDeleteClient = 3,
		eUpdateClient=4,eFindClient=5,eShowTransactionsMenu=6,
		eManageUsers=7,eLoginRegister=8,eCurrencyExchange=9,eExit=10
	};

	static void _PerformMainMenuOption(enMainScreenOptions);
	static void _ReturnToMainMenuScreen();
	static void _ShowAllClientsScreen();
	static void _ShowAddNewClientScreen();
	static void _ShowDeleteClientScreen();
	static void _ShowUpdateClientScreen();
	static void _ShowFindClientScreen();
	static void _ShowTransactionsMenuScreen();
	static void _ShowManageUsersMenuScreen();
	static void _Logout();
	static void _ShowLoginRegisterScreen();
	static void _ShowCurrencyExchangeMainScreen();
public:
	static void showMainMenuScreen();

};

