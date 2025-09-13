#pragma once
#include "clsScreen.h";
#include "clsUser.h";
class clsLoginRegisterScreen : protected clsScreen
{
private:
	static void printLoginRegisterRecordLine(clsUser::stLoginRegisterRecord);
public:
	static void showLoginRegisterScreen();
};

