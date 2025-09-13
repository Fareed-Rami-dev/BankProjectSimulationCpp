#pragma once
#include "clsScreen.h";
#include "clsBankClient.h";
class clsTransactionsScreen: protected clsScreen
{
private:
	enum enTransactionMenuOption
	{
		eDeposit=1,eWithdraw=2,eShowTotalBalance=3,
		eTransfer=4,eTransferLog=5,eShowMainMenu=6
	};
	static short readTransactionsMenuOption();
	static void _showDepositScreen();
	static void _showWithdrawScreen();
	static void _showTotalBalancesScreen();
	static void _returnToTransactionsMenuScreen();
	static void _PerformTransactionsMenuOperation(enTransactionMenuOption);
	static void _ShowTransferScreen();
	static void _ShowTransferLogScreen();
public:
	static void showTransactionsMenu();

};

