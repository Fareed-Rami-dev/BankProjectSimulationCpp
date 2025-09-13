#include "clsFindUserScreen.h"
#include "clsInputValidate.h";
void clsFindUserScreen::_PrintUser(clsUser User)
{
    cout << "\nUser Card:";
    cout << "\n___________________";
    cout << "\nFirstName   : " << User.getFirstName();
    cout << "\nLastName    : " << User.getLastName();
    cout << "\nFull Name   : " << User.getFullName();
    cout << "\nEmail       : " << User.getEmail();
    cout << "\nPhone       : " << User.getPhone();
    cout << "\nUserName    : " << User.getUserName();
    cout << "\nPassword    : " << User.getPassword();
    cout << "\nPermissions : " << User.getPermissions();
    cout << "\n___________________\n";
}
void clsFindUserScreen::ShowFindUserScreen()
{
    _drawScreenHeader("\t  Find User Screen");
    string username;
    username = clsInputValidate::readString("Please enter username\n");
    while (!clsUser::DoesUserExist(username))
    {
        username = clsInputValidate::readString("\nUser is not found,choose another one");
    }
    clsUser User1 = clsUser::Find(username);
    if (!User1.isEmpty())
    {
        cout << "User Found\n";
    }
    else
    {
        cout << "User was not found\n";
    }
    _PrintUser(User1);
}
