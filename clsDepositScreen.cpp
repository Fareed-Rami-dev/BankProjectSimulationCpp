#include "clsDepositScreen.h"
#include "clsInputValidate.h";
void clsDepositScreen::_printClient(clsBankClient c)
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
string clsDepositScreen::_ReadAccountNumber()
{
	string accNum = "";
	accNum = clsInputValidate::readString("Please enter account number");
	return accNum;
}
void clsDepositScreen::showDepositScreen()
{
	_drawScreenHeader("\t   Deposit Screen");
	string accNum = _ReadAccountNumber();
	while (!clsBankClient::DoesClientExist(accNum))
	{
		printf("\nClient with [%s account number ] does not exist\n", accNum.c_str());
		accNum = _ReadAccountNumber();
	}
	clsBankClient client = clsBankClient::Find(accNum);
	_printClient(client);
	double amountToDeposit = 0;
	amountToDeposit = clsInputValidate::readNumberInRange<double>(1.00, 5000.000,"Please enter amount to deposit [1,5000]\n");
	char confirmChoice = 'n';
	confirmChoice = clsInputValidate::readOneCharacter("\nAre you sure you want to perform this transaction? y/n\n");
	if (confirmChoice == 'y')
	{
		client.Deposit(amountToDeposit);
		cout << "\nAmount Deposited Successfully";
		cout << "\nNew Balance is: " << client.getAccountBalance() << endl;
    }
	else
	{
		clog << "Account Deposit with amount: " << amountToDeposit << " for account number"
			<< accNum << " operation has been Rejected manually by user\n";
	}
}