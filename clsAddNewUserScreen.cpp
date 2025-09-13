#include "clsAddNewUserScreen.h"
#include "clsInputValidate.h";
void clsAddNewUserScreen::_ReadUserInfo(clsUser& c)
{
	c.setFirstName(clsInputValidate::readString("Enter first name\n"));
	c.setLastName(clsInputValidate::readString("Enter last name\n"));
	c.setEmail(clsInputValidate::readString("Enter Email"));
	c.setPhone(clsInputValidate::readString("Enter phone"));
	c.setPassword(clsInputValidate::readString("Enter Password\n"));
	cout << "\t\t\t\tPermissions\n";
	c.setPermissions(_ReadPermissionsToSet());
}
void clsAddNewUserScreen::_PrintUser(clsUser User)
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
int32_t clsAddNewUserScreen::_ReadPermissionsToSet()
{
    int32_t Permissions = 0;
    char choice = 'n';
    choice = clsInputValidate::readOneCharacter("Do you want to give full access? y/n\n");
    if (choice == 'y')
    {
        return -1; // -1 means all permissions are given
    }
    cout << "\nDo you want to gives access to: \n\n";

    choice = clsInputValidate::readOneCharacter("Show Client List? y/n\n");
    if (choice == 'y')
    {
        Permissions += static_cast<int32_t>(clsUser::enPermissions::pListClients);
    }

    choice = clsInputValidate::readOneCharacter("Delete client? y/n\n");
    if (choice == 'y')
    {
        Permissions += static_cast<int32_t>(clsUser::enPermissions::pDeleteClient);
    }

    choice = clsInputValidate::readOneCharacter("Update Client? y/n\n");
    if (choice == 'y')
    {
        Permissions += static_cast<int32_t>(clsUser::enPermissions::pUpdateClients);
    }

    choice = clsInputValidate::readOneCharacter("Find Client? y/n\n");
    if (choice == 'y')
    {
        Permissions += static_cast<int32_t>(clsUser::enPermissions::pFindClient);
    }

    choice = clsInputValidate::readOneCharacter("Transactions? y/n\n");
    if (choice == 'y')
    {
        Permissions += static_cast<int32_t>(clsUser::enPermissions::pTranactions);
    }

    choice = clsInputValidate::readOneCharacter("Manage Users? y/n\n");
    if (choice == 'y')
    {
        Permissions += static_cast<int32_t>(clsUser::enPermissions::pManageUsers);
    }
    choice = clsInputValidate::readOneCharacter("Show Login Register? y/n\n");
    if (choice == 'y')
    {
        Permissions += clsUser::enPermissions::pShowLogInRegister;
    }

    return Permissions;
}
void clsAddNewUserScreen::showAddNewUserScreen()
{
    _drawScreenHeader("\t  Add New User Screen");
    string userName = "";
    userName = clsInputValidate::readString("Please enter username\n");
    while (clsUser::DoesUserExist(userName))
    {
        userName = clsInputValidate::readString("Username is already used...choose another one\n");
    }
    clsUser newUser = clsUser::getAddNewUserObject(userName);
    _ReadUserInfo(newUser);
    clsUser::enSaveResults SaveResult;
    SaveResult = newUser.Save();
    switch (SaveResult)
    {
    case clsUser::enSaveResults::svSucceeded:
        {
            cout << "\nUser added successfully..\n";
            _PrintUser(newUser);
            break;
        }
    case clsUser::enSaveResults::svFailedEmptyObject:
    {
        cout << "Error: User was not saved because it is empty\n";
        break;
    }
    case clsUser::enSaveResults::svFaildUserExists:
    {
        cout << "Error: User was not saved because username is already used\n";
        break;
    }
    }
}