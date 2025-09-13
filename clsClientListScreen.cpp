#include "clsClientListScreen.h"
#include <iomanip>
void clsClientListScreen::printClientRecordLine(clsBankClient c)
{
	cout << setw(8) << left << "" << "| " << setw(15) << left << c.getAccNum();
	cout << "| " << setw(20) << left << c.getFullName();
	cout << "| " << setw(12) << left << c.getPhone();
	cout << "| " << setw(20) << left << c.getEmail();
	cout << "| " << setw(10) << left << c.getPinCode();
	cout << "| " << setw(12) << left << c.getAccountBalance();
}
void  clsClientListScreen::showClientsList()
{
	if (!checkAccessRight(clsUser::enPermissions::pListClients))
	{
		return;
	}
	vector<clsBankClient> vec = clsBankClient::getClientsList();
	string title = "\t Client List Screen";
	string subtitle = "\t    (" + to_string(vec.size()) + ") Clients";
	_drawScreenHeader(title, subtitle);
	cout << setw(8) << left << " " << "\n\t--------------------------------------------";
	cout << "----------------------------------------------\n" << endl;
	cout << setw(8) << left << "" << "| " << left << setw(15) << "Account Number";
	cout << "| " << left << setw(20) << "Client Name";
	cout << "| " << left << setw(12) << "Phone";
	cout << "| " << left << setw(20) << "Email";
	cout << "| " << left << setw(10) << "Pin Code";
	cout << "| " << left << setw(12) << "Balance";
	cout << setw(8) << left << "" << "\n\t_______________________________________________________";
	cout << "_________________________________________\n" << endl;
	if (vec.size() == 0)
	{
		cout << "\t\t\tNo Clients Avaiable in the system!\n";
	}
	else
	{
		for (clsBankClient c : vec)
		{
			printClientRecordLine(c);
			cout << endl;
		}
	}
	cout << setw(8) << left << "" << "\n\t_______________________________________________________";
	cout << "_________________________________________\n" << endl;
}

