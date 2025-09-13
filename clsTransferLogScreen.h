#pragma once
#include "clsScreen.h";
#include "clsBankClient.h";
class clsTransferLogScreen : protected clsScreen
{
private:
	static void PrintTransferLogRecordLine(clsBankClient::stTransferLogRecord);
public:
	static void ShowTransferLogScreen();
};

