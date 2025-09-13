#include "clsListUsersScreen.h"
#include <iomanip>
void clsListUsersScreen::_PrintUserRecordLine(clsUser c)
{
	cout << setw(8) << left << "" << "| " << setw(12) << left << c.getUserName();
	cout << "| " << setw(25) << left << c.getFullName();
	cout << "| " << setw(12) << left << c.getPhone();
	cout << "| " << setw(20) << left << c.getEmail();
	cout << "| " << setw(10) << left << c.getPassword();
	cout << "| " << setw(12) << left << c.getPermissions();
}
void clsListUsersScreen::showUsersList()
{
	vector<clsUser> vec = clsUser::getUsersList();
	string title = "\t User List Screen";
	string subtitle = "\t    (" +
		to_string(vec.size()) + ") User" 
		+ (vec.size() > 1 ? "s" : "");
	_drawScreenHeader(title, subtitle);
	cout << setw(8) << left << "" << "\n\t_______________________________________________________";
	cout << "______________________________________________\n" << endl;

	cout << setw(8) << left << "" << "| " << left << setw(12) << "UserName";
	cout << "| " << left << setw(25) << "Full Name";
	cout << "| " << left << setw(12) << "Phone";
	cout << "| " << left << setw(20) << "Email";
	cout << "| " << left << setw(10) << "Password";
	cout << "| " << left << setw(12) << "Permission Key Value";
	cout << setw(8) << left << "" << "\n\t_______________________________________________________";
	cout << "______________________________________________\n" << endl;
	if (vec.empty())
	{
		cout << "\t\t\t\tNo Users avaiable in the system!\n";
	}
	else
	{
		for (clsUser u : vec)
		{
			_PrintUserRecordLine(u);
			cout << endl;
		}
	}

	cout << setw(8) << left << "" << "\n\t_______________________________________________________";
	cout << "______________________________________________\n" << endl;
}