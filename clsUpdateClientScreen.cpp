#include "clsUpdateClientScreen.h"
#include "clsInputValidate.h";
void clsUpdateClientScreen::_PrintClient(clsBankClient c)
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
void clsUpdateClientScreen::ReadClientInfo(clsBankClient &c)
{
	c.setFirstName(clsInputValidate::readString("\nEnter first name\n"));
	c.setLastName(clsInputValidate::readString("Enter last name\n"));
	c.setEmail(clsInputValidate::readString("Enter email\n"));
	c.setPhone(clsInputValidate::readString("Enter phone\n"));
	c.setPinCode(clsInputValidate::readString("Enter PIN Code\n"));
	c.setAccountBalance(clsInputValidate::readNumber<float>("Enter account balance\n"));
}
void clsUpdateClientScreen::showUpdateClientScreen()
{
	if (!checkAccessRight(clsUser::enPermissions::pUpdateClients))
	{
		return;
	}
	string accNum = "";
	accNum = clsInputValidate::readString("Please enter account number\n");
	while (!clsBankClient::DoesClientExist(accNum))
	{
		accNum = clsInputValidate::readString("Account Client is not found... choose another one\n");
	}
	clsBankClient c = clsBankClient::Find(accNum);
	_PrintClient(c);
	char choice = 'n';
	choice = clsInputValidate::readOneCharacter("Are you sure you want to update this client? y/n\n");
	if (choice == 'y')
	{
		cout << "\n\nUpdate Client Info\n";
		cout << "-----------------------------" << endl;
		ReadClientInfo(c);
		clsBankClient::enSaveResults SaveResult;
		SaveResult = c.Save();
		switch (SaveResult)
		{
		case clsBankClient::enSaveResults::svSucceeded:
		{
			cout << "\nAccount Updated Successfully\n";
			_PrintClient(c);
			break;
		}
		case clsBankClient::enSaveResults::svFaildEmptyObject:
		{
			cout << "Error: Account not saved becuase it is empty\n";
			break;
		}
		}
	}
	else
	{
		cout << "Account Update Request REJECTED by user\n";
	}

}