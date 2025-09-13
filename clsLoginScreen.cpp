#include "clsLoginScreen.h"
#include "clsInputValidate.h";
#include "clsMainScreen.h";
#include "Global.h";
bool clsLoginScreen::_Login()
{
	bool loginFailed = false;
	short FailedLoginCount = 0;
	string username, password;
	do
	{ 
		if (loginFailed)
		{
			++FailedLoginCount;
			cout << "Invalid Username/Password!\n";
			cout << "You have " << 3 - FailedLoginCount << " Trial(s) to login\n";
		}
		if (FailedLoginCount == 3)
		{
			cout << "You are locked after 3 failed login trials\n";
			return false;
		}
		username = clsInputValidate::readString("Enter username\n");
		password = clsInputValidate::readString("Enter Password\n");
		currentUser = new clsUser(clsUser::Find(username, password));
		loginFailed = currentUser->isEmpty();
	} while (loginFailed);
	currentUser->RegisterLogin();
	clsMainScreen::showMainMenuScreen();
	return true;
}
bool clsLoginScreen::showLoginScreen()
{
	system("cls");
	_drawScreenHeader("\t  Login Screen");
	return _Login();
}