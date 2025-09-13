#include "clsWithdrawScreen.h"
#include "clsInputValidate.h"
void clsWithdrawScreen::_printClient(clsBankClient c)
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
string clsWithdrawScreen::_ReadAccountNumber()
{
	string accNum = "";
	accNum = clsInputValidate::readString("Please enter account number");
	return accNum;
}
void clsWithdrawScreen::showWithdrawScreen()
{
	_drawScreenHeader("\t   Withdraw Screen");
	string accNum = _ReadAccountNumber();
	while (!clsBankClient::DoesClientExist(accNum))
	{
		printf("Client with [%s] does not exist\n",accNum.c_str());
		accNum = clsInputValidate::readString("Please choose another account number\n");
	}
	clsBankClient c = clsBankClient::Find(accNum);
	_printClient(c);
	double amountToWithdraw = 0;
	amountToWithdraw = clsInputValidate::readNumberInRange<double>(1.00, 5000.00,"Please enter amount you want to withdraw [1,5000]\n");
	char confirmChoice = 'n';
	confirmChoice = clsInputValidate::readOneCharacter("Are you sure you want to perform this transaction? y/n\n");
	if (confirmChoice == 'y')
	{
		if (c.Withdraw(amountToWithdraw) == true)
		{
			cout << "Amount Withdrawn Successfully\n";
			cout << "New Balance is: " << c.getAccountBalance() << endl;
		}
		else
		{
			cout << "\nCannot withdraw, Insuffecient Balance!\n";
			cout << "\nAmount you want to withdraw is: " << amountToWithdraw;
			cout << "\nYour Balance is: " <<c.getAccountBalance()<<endl;
		}
	}
	else
	{
		printf("Attempt to withdraw amount %lf from account number %s has been rejected by user\n", amountToWithdraw, c.getAccNum().c_str());
	}
}