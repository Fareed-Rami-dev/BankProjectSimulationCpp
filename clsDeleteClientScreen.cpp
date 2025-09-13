#include "clsDeleteClientScreen.h"
#include "clsInputValidate.h";
void clsDeleteClientScreen::_PrintClient(clsBankClient c)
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
void clsDeleteClientScreen::showDeleteClientScreen()
{
	if (!checkAccessRight(clsUser::enPermissions::pDeleteClient))
	{
		return;
	}
	_drawScreenHeader("\tDelete Client Screen");
	string accNum = "";
	accNum = clsInputValidate::readString("Please enter account number");
	while (!clsBankClient::DoesClientExist(accNum))
	{
		accNum = clsInputValidate::readString("Account Number not found.. enter another stirng");
    }
	clsBankClient c = clsBankClient::Find(accNum);
	_PrintClient(c);
	char choice = 'n';
	choice = clsInputValidate::readOneCharacter("\nAre you sure you want to delete this client? y/n\n");
	if (choice == 'y')
	{
		if (c.MarkClientAccountForDeletion() == true)
		{
			cout << "\nClient Deleted Successfully\n";
			_PrintClient(c);
		}
	}
	else
	{
		cout << "Client Deletion was REJECTED by user\n";
	}
}