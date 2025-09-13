#pragma 
#include "clsScreen.h";
#include "clsUser.h";
class clsLoginScreen : protected clsScreen
{
private:
	static bool _Login();
public:
	static bool showLoginScreen();
};

