#include "clsLoginRegisterScreen.h"
#include <iomanip>
void clsLoginRegisterScreen::printLoginRegisterRecordLine(clsUser::stLoginRegisterRecord r)
{
	cout << setw(8) << left << "" << "| " << setw(35) << left << r.DateTime;
	cout << "| " << setw(20) << left << r.UserName;
	cout << "| " << setw(20) << left << r.Password;
	cout << "| " << setw(20) << left << r.permissions;
}
void clsLoginRegisterScreen::showLoginRegisterScreen()
{
	if (!checkAccessRight(clsUser::enPermissions::pShowLogInRegister))
	{
		return;
	}
	vector<clsUser::stLoginRegisterRecord>vec = clsUser::getLoginRegisterList();
	string title = "\tLogin Register List Screen";
	string subtitle = "\t\t(" + to_string(vec.size()) +
		") Record" + (vec.size() > 1 ? "s" : "");
	_drawScreenHeader(title, subtitle);
	cout << setw(8) << left << "" << "\n\t_______________________________________________________";
	cout << "_________________________________________\n" << endl;

	cout << setw(8) << left << "" << "| " << left << setw(35) << "Date/Time";
	cout << "| " << left << setw(20) << "UserName";
	cout << "| " << left << setw(20) << "Password";
	cout << "| " << left << setw(10) << "Permissions";
	cout << setw(8) << left << "" << "\n\t_______________________________________________________";
	cout << "_________________________________________\n" << endl;
	if (vec.size() == 0)
	{
		cout << "\t\t\t\tNo Logins Available in the system\n";
	}
	else
	{
		for (clsUser::stLoginRegisterRecord record : vec)
		{
			printLoginRegisterRecordLine(record);
			cout << endl;
		}
	}
	cout << setw(8) << left << "" << "\n\t_______________________________________________________";
	cout << "_________________________________________\n" << endl;

}