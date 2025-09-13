#include "clsFindClientScreen.h"
#include "clsInputValidate.h";
void clsFindClientScreen::_PrintClient(clsBankClient c)
{
	cout << "\nClient Card:";
	cout << "\n___________________";
	cout << "\nFirst Name    :" << c.getFirstName() << endl;
	cout << "Last Name:  " << c.getLastName() << endl;
	cout << "Full Name: " << c.getFullName() << endl;
	cout << "Email:   " << c.getEmail() << endl;
	cout << "Phone    " << c.getPhone() << endl;
	cout << "Account Number:     " << c.getAccNum() << endl;
	cout << "Password:      " << c.getPinCode() << endl;
	cout << "Balance:     " << c.getAccountBalance() << endl;
	cout << "\n___________________\n";
}
void clsFindClientScreen::ShowFindClientScreen()
{
	if (!checkAccessRight(clsUser::enPermissions::pFindClient))
	{
		return;
	}
	string accNum = "";
	accNum = clsInputValidate::readString("\nPlease enter accout number");
	while (!clsBankClient::DoesClientExist(accNum))
	{
		accNum = clsInputValidate::readString("\nAccount number not found... please choose another one\n");
	}
	clsBankClient c = clsBankClient::Find(accNum);
	if (!c.isEmpty())
	{
		cout << "Client Found";
	}
	else
	{
		cout << "Client Not Found\n";
	}
	_PrintClient(c);
}