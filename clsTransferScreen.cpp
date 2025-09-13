#include "clsTransferScreen.h"
#include "clsInputValidate.h";
void clsTransferScreen::_PrintClient(clsBankClient Client)
{
    cout << "\nClient Card:";
    cout << "\n___________________\n";
    cout << "\nFull Name   : " << Client.getFullName();
    cout << "\nAcc. Number : " << Client.getAccNum();
    cout << "\nBalance     : " << Client.getAccountBalance();
    cout << "\n___________________\n";
}
string clsTransferScreen::_ReadAccountNumber()
{
    string accNum = "";
    accNum = clsInputValidate::readString("Please enter account number\n");\
        while (!clsBankClient::DoesClientExist(accNum))
        {
            accNum = clsInputValidate::readString("Account number not found.. please choose another one\n");
        }
    return accNum;
}
float clsTransferScreen::ReadAmount(clsBankClient source)
{
    float amount;
    amount = clsInputValidate::readPositiveNumber<float>("Enter transfer amount\n");
    while (amount > source.getAccountBalance())
    {
        amount = clsInputValidate::readPositiveNumber<float>("Amount exceeds the avaiable.. enter another amount\n");
     }
    return amount;
}
void clsTransferScreen::ShowTransferScreen()
{
    _drawScreenHeader("\t Transfter Screen");
    cout << "Entering Source Account Number:\n";
    clsBankClient source = clsBankClient::Find(_ReadAccountNumber());
    _PrintClient(source);
    putchar('\n'); putchar('\n'); putchar('\n'); putchar('\n');
    cout << "Entering Destination Account Number\n";
    clsBankClient dest = clsBankClient::Find(_ReadAccountNumber());
    _PrintClient(dest);
    float amount = ReadAmount(source);
    char choice = 'n';
    choice = clsInputValidate::readOneCharacter("Are you sure you want to perform this operation?y/n\n");
    if (choice == 'y')
    {
        if (source.Transfer(amount, dest, currentUser->getUserName()))
        {
            cout << "\nTransfer Done Successfully\n";
        }
        else
        {
            cerr << "Transfer Failed\n";
        }
    }
    else
    {
        printf("Attempt to transfer amount %.4f from account number %s has been rejected bu user\n", amount, source.getAccNum().c_str());
    }
    _PrintClient(source); putchar('\n');
    _PrintClient(dest);
}