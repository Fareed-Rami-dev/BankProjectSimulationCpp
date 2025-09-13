#include "clsTotalBalancesScreen.h"
#include "clsUtil.h";
#include <iomanip>
void clsTotalBalancesScreen::printClientRecordBalanceLine(clsBankClient c)
{
	cout << setw(25) << left << "" << "| " << setw(15) << left << c.getAccNum();
	cout << "| " << setw(40) << left << c.getFullName();
	cout << "| " << setw(12) << left << c.getAccountBalance();
}
void clsTotalBalancesScreen::showTotalBalances()
{
	vector<clsBankClient> vec = clsBankClient::getClientsList();
	string title = "\t  Balances List Screen";
	string subTitle = "\t    (" + to_string(vec.size()) + ") client" + (vec.size() > 1 ? "s" : "");
	_drawScreenHeader(title, subTitle);
	cout << setw(25) << left << "" << "\n\t\t_______________________________________________________";
	cout << "__________________________\n" << endl;
	cout << setw(25) << left << "" << "| " << left << setw(15) << "Account Number";
	cout << "| " << left << setw(40) << "Client Name";
	cout << "| " << left << setw(12) << "Balance\n";
	cout << setw(25) << left <<"\t\t\t_______________________________________________________";
	cout << "__________________________\n" << endl;
	double totalBalances = 0;
	totalBalances = clsBankClient::getTotalBalances();
	if (vec.size() == 0)
	{
		cout << "\t\t\tNo Clinets Avaiable in the system\n";
	}
	else
	{
		for (clsBankClient c : vec)
		{
			printClientRecordBalanceLine(c);
			cout << endl;
		}
	}
	cout << setw(25) << left << "" << "\n\t\t_______________________________________________________";
	cout << "__________________________\n" << endl;
	cout << setw(8) << left << "" << "\t\t\t\t    Total Balances = " << totalBalances << endl;
	cout << setw(8) << left << "" << "\t\t\t\t  ( " << clsUtil::NumberToText(totalBalances) << ")";
	cout << endl;
}