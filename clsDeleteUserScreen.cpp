#include "clsDeleteUserScreen.h"
#include "clsInputValidate.h";
void clsDeleteUserScreen::_PrintUser(clsUser User)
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
void clsDeleteUserScreen::ShowDeleteUserScreen()
{
    _drawScreenHeader("\tDelete User Screen");
    string username = "";
    username = clsInputValidate::readString("Please enter username");
    while (!clsUser::DoesUserExist(username))
    {
        username = clsInputValidate::readString("User is not found.. choose another one\n");
    }
    clsUser user1 = clsUser::Find(username);
    _PrintUser(user1);
    char choice = 'n';
    choice = clsInputValidate::readOneCharacter("Are you sure you want to delete this user?y/n\n");
    if (choice == 'y')
    {
        if (user1.MarkUserForDeletionAndSave() == true)
        {
            cout << "\nUser Deleted Successfully\n";
            _PrintUser(user1);
        }
        else
        {
            cout << "Error: user was not deleted\n";
        }
    }
    else
    {
        printf("Delete request for username %s has been rejected manually\n", user1.getUserName().c_str());
    }
}