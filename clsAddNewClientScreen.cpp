#include "clsAddNewClientScreen.h"
#include "clsInputValidate.h";
void clsAddNewClientScreen::_ReadClientInfo(clsBankClient& c)
{
	c.setFirstName(clsInputValidate::readString("\nEnter first name\n"));
	c.setLastName(clsInputValidate::readString("Enter last name\n"));
	c.setEmail(clsInputValidate::readString("Enter email\n"));
	c.setPhone(clsInputValidate::readString("Enter phone\n"));
	c.setPinCode(clsInputValidate::readString("Enter PIN Code\n"));
	c.setAccountBalance(clsInputValidate::readNumber<float>("Enter account balance\n"));
}
void clsAddNewClientScreen::_PrintClient(clsBankClient c)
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
void clsAddNewClientScreen::showAddNewClientScreen()
{
	if (!checkAccessRight(clsUser::enPermissions::pAddNewClient))
	{
		return;
	}
	_drawScreenHeader("\t  Add New Client Screen");
	string accountNumber = "";
	accountNumber = clsInputValidate::readString("Please enter account number\n");
	while (clsBankClient::DoesClientExist(accountNumber))
	{
		accountNumber = clsInputValidate::readString("Account number is already used.. please choose another one\n");
	}
	clsBankClient newClient = clsBankClient::GetAddNewClientObject(accountNumber);
	_ReadClientInfo(newClient);
	clsBankClient::enSaveResults SaveResult;
	SaveResult = newClient.Save();
	switch (SaveResult)
	{
	case clsBankClient::enSaveResults::svSucceeded:
	{
		cout << "\nAccount added successfully\n";
		_PrintClient(newClient);
		break;
	}
	case clsBankClient::enSaveResults::svFaildEmptyObject:
	{
		cout << "\nError: Account was not saved because it's empty\n";
		break;
	}
	case clsBankClient::enSaveResults::svFailedAccountNumExists:
	{
		cout << "\nError: Account was not saved because account number is used!\n";
	    break;
	}
	}
}