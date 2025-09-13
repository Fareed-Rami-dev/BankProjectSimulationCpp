#include "clsScreen.h";
void clsScreen::_drawScreenHeader(string title, string subtitle)
{
	cout << "\t\t\t\t\t______________________________________";
	cout << "\n\n\t\t\t\t\t   " << title;
	if (subtitle != "")
	{
		cout << "\n\t\t\t\t\t  " << subtitle;
	}
	cout<<"\n\t\t\t\t\t______________________________________\n\n";
	cout << "\n\t\t\t\t\tUser: " << currentUser->getUserName() << endl;
	cout << "\t\t\t\t\tDate: " << clsDate::dateToString(clsDate(),"/") << endl;
}
bool clsScreen::checkAccessRight(clsUser::enPermissions p)
{
	if (!currentUser->CheckAccessPermission(p))
	{
		cout << "\t\t\t\t\t______________________________________";
		cout << "\n\n\t\t\t\t\t  Access Denied! Contact your Admin.";
		cout << "\n\t\t\t\t\t______________________________________\n\n";
		return false;
	}
	else
	{
		return true;
	}
}