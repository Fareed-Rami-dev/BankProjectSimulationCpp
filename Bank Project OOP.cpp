#include <iostream>
#include "clsBankClient.h"
#include "clsInputValidate.h"
#include "clsLoginScreen.h";
#include "Global.h";
#include "clsCurrency.h";
using namespace std;

int main()
{
	while (true)
	{
		if (!clsLoginScreen::showLoginScreen())
		{
			break;
		}
    }
	//Before exiting the main function
	delete currentUser;
}