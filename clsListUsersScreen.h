#pragma once
#include "clsScreen.h";
#include "clsUser.h";
class clsListUsersScreen : protected clsScreen
{
private:
	static void _PrintUserRecordLine(clsUser);
public:
	static void showUsersList();

};

