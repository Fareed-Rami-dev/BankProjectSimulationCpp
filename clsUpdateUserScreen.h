#pragma once
#include "clsScreen.h";
#include "clsUser.h"''
class clsUpdateUserScreen : protected clsScreen
{
private:
	static void _ReadUserInfo(clsUser&);
	static void _PrintUser(clsUser);
	static int32_t _ReadPermissionsToSet();
public:
	static void showUpdateUserScreen();
};

