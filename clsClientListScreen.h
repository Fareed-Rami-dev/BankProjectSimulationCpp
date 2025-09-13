#pragma once
#include "clsBankClient.h";
#include "clsScreen.h";
class clsClientListScreen: protected clsScreen 
{
private:
	static void printClientRecordLine(clsBankClient);

public:
	static void showClientsList();

};

