#include "clsTransactionsScreen.h";
#include "clsInputValidate.h";
#include "clsDepositScreen.h";
#include "clsWithdrawScreen.h";
#include "clsTotalBalancesScreen.h";
#include "clsTransferScreen.h";
#include "clsTransferLogScreen.h";
#include <iomanip>
#include <thread>
#include <chrono>
short clsTransactionsScreen::readTransactionsMenuOption()
{
	cout << setw(37) << left << "" << "Choose what you want to do\n";
	short choice = clsInputValidate::readNumberInRange<short>(1,6,"[1 to 6] inclusive\n");
	return choice;
}
void clsTransactionsScreen::_showDepositScreen()
{
	system("cls");
	clsDepositScreen::showDepositScreen();
	_returnToTransactionsMenuScreen();
}
void clsTransactionsScreen::_showWithdrawScreen()
{
	system("cls");
	clsWithdrawScreen::showWithdrawScreen();
	_returnToTransactionsMenuScreen();
}
void clsTransactionsScreen::_showTotalBalancesScreen()
{
	system("cls");
	clsTotalBalancesScreen::showTotalBalances();
	_returnToTransactionsMenuScreen();
}
void clsTransactionsScreen::_returnToTransactionsMenuScreen()
{
	cout << "Press any key to return to Transcation Screen Menu\n";
	system("pause>0");
	showTransactionsMenu();
}
void clsTransactionsScreen::_PerformTransactionsMenuOperation(enTransactionMenuOption tmo)
{
	switch (tmo)
	{
	case enTransactionMenuOption::eDeposit:
	{
		system("cls");
		_showDepositScreen();
		_returnToTransactionsMenuScreen();
		break;
	}
	case enTransactionMenuOption::eWithdraw:
	{
		system("cls");
		_showWithdrawScreen();
		_returnToTransactionsMenuScreen();
		break;
	}
	case enTransactionMenuOption::eShowTotalBalance:
	{
		system("cls");
		_showTotalBalancesScreen();
		_returnToTransactionsMenuScreen();
		break;
	}
	case enTransactionMenuOption::eTransfer:
	{
		system("cls");
		_ShowTransferScreen();
		_returnToTransactionsMenuScreen();
		break;
	}
	case enTransactionMenuOption::eTransferLog:
	{
		system("cls");
		_ShowTransferLogScreen();
		_returnToTransactionsMenuScreen();
		break;
	}
	case enTransactionMenuOption::eShowMainMenu:
	{
		// will be handled automatically by main screen
	}
	}
}
void clsTransactionsScreen::showTransactionsMenu()
{
	if (!checkAccessRight(clsUser::enPermissions::pTranactions))
	{
		return;
	}
	system("cls");
	_drawScreenHeader("\t  Transactions Scren");
	cout << setw(37) << left << "" << "===========================================\n";
	cout << setw(37) << left << "" << "\t\t  Transactions Menu\n";
	cout << setw(37) << left << "" << "===========================================\n";
	cout << setw(37) << left << "" << "\t[1] Deposit.\n";
	cout << setw(37) << left << "" << "\t[2] Withdraw.\n";
	cout << setw(37) << left << "" << "\t[3] Total Balances.\n";
	cout << setw(37) << left << "" << "\t[4] Transfer.\n";
	cout << setw(37) << left << "" << "\t[5] Transfer Log.\n";
	cout << setw(37) << left << "" << "\t[6] Main Menu.\n";	cout << setw(37) << left << "" << "===========================================\n";
	_PerformTransactionsMenuOperation(static_cast<enTransactionMenuOption>(readTransactionsMenuOption()));
}
void clsTransactionsScreen::_ShowTransferScreen()
{
	clsTransferScreen::ShowTransferScreen();
}
void clsTransactionsScreen::_ShowTransferLogScreen()
{
	clsTransferLogScreen::ShowTransferLogScreen();
}