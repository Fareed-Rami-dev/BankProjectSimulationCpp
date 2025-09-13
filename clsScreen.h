#pragma once
#include <iostream>
using namespace std;
#include "clsUser.h";
#include "Global.h";
#include "clsDate.h";
class clsScreen
{
protected:
	static void _drawScreenHeader(string, string= "");
	static bool checkAccessRight(clsUser::enPermissions);
};

