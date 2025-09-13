#include "clsUpdateUserScreen.h"
#include "clsInputValidate.h";
#include "clsBankClient.h";
void clsUpdateUserScreen::_ReadUserInfo(clsUser& user)
{
	user.setFirstName(clsInputValidate::readString("Enter first name\n"));
	user.setLastName(clsInputValidate::readString("Enter last name\n"));
	user.setEmail(clsInputValidate::readString("Enter email\n"));
	user.setPhone(clsInputValidate::readString("Enter phone\n"));
	user.setPassword(clsInputValidate::readString("Enter PIN\n"));
	user.setPermissions(_ReadPermissionsToSet());
}
void clsUpdateUserScreen::_PrintUser(clsUser User)
{
    cout << "\nUser Card:";
    cout << "\n___________________";
    cout << "\nFirstName   : " << User.getFirstName();
    cout << "\nLastName    : " << User.getLastName();
    cout << "\nFull Name   : " << User.getFullName();
    cout << "\nEmail       : " << User.getEmail();
    cout << "\nPhone       : " << User.getPhone();
    cout << "\nUser Name   : " << User.getUserName();
    cout << "\nPassword    : " << User.getPassword();
    cout << "\nPermissions : " << User.getPermissions();
    cout << "\n___________________\n";
}
int32_t clsUpdateUserScreen::_ReadPermissionsToSet()
{
    int32_t permissions=0;
    char choice = 'n';
    choice = clsInputValidate::readOneCharacter("Do you want to give full acccess? y/n\n");
    if (choice == 'y')
    {
        permissions = -1;
        return permissions;
    }
    else
    {
        choice = clsInputValidate::readOneCharacter("Do you want to give access to show client list?\n");
        if (choice == 'y')
        {
            permissions += clsUser::enPermissions::pListClients;
        }
        choice = clsInputValidate::readOneCharacter("Do you want to give access to add new client?y/n\n");
        if (choice == 'y')
        {
            permissions += clsUser::enPermissions::pAddNewClient;
        }
        choice = clsInputValidate::readOneCharacter("Do you want to give access to delete client?y/n\n");
        if (choice == 'y')
        {
            permissions += clsUser::enPermissions::pDeleteClient;
        }
        choice = clsInputValidate::readOneCharacter("Do you want to give access to update client y/n?\n");
        if (choice == 'y')
        {
            permissions += clsUser::enPermissions::pUpdateClients;
        }
        choice = clsInputValidate::readOneCharacter("Do you want to give access to find client? y/n\n");
        if (choice == 'y')
        {
            permissions += clsUser::enPermissions::pFindClient;
        }
        choice = clsInputValidate::readOneCharacter("Do you want to give access to Transactions?y/n\n");
        if (choice == 'y')
        {
            permissions += clsUser::enPermissions::pTranactions;
        }
        choice = clsInputValidate::readOneCharacter("Do you want to give access to Manage Users? y/n\n");
        if (choice == 'y')
        {
            permissions += clsUser::enPermissions::pManageUsers;
        }
        choice = clsInputValidate::readOneCharacter("Show Login Register? y/n\n");
        if (choice == 'y')
        {
            permissions += clsUser::enPermissions::pShowLogInRegister;
        }
        return permissions;
    }
}
void clsUpdateUserScreen::showUpdateUserScreen()
{
    _drawScreenHeader("\t  Update User Screen");
    string accNum;
    accNum = clsInputValidate::readString("Please enter account number\n");
    while (!clsUser::DoesUserExist(accNum))
    {
        accNum = clsInputValidate::readString("Account number not found.. please choose another one\n");
    }
    clsUser User1 = clsUser::Find(accNum);
    _PrintUser(User1);
    char choice = 'n';
    choice = clsInputValidate::readOneCharacter("Are you sure you want to update this User? y/n\n");
    if (choice == 'y')
    {
        cout << "\n\nUpdate Client Info\n";
        cout << "-----------------------------" << endl;
        _ReadUserInfo(User1);
        clsUser::enSaveResults SaveResult;
        SaveResult = User1.Save();
        switch (SaveResult)
        {
        case clsBankClient::enSaveResults::svSucceeded:
        {
            cout << "\nUser Updated Successfully\n";
            _PrintUser(User1);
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
        printf("Attempt to update account info with username %s manually Rejected by user\n", User1.getUserName().c_str());
    }

}