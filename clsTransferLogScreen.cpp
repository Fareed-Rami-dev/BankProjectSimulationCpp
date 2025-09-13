#include "clsTransferLogScreen.h"
void clsTransferLogScreen::PrintTransferLogRecordLine(clsBankClient::stTransferLogRecord TransferLogRecord)
{
	cout << setw(8) << left << "" << "| " << setw(23) << left << TransferLogRecord.DateTime;
	cout << "| " << setw(8) << left << TransferLogRecord.SourceAccountNumber;
	cout << "| " << setw(8) << left << TransferLogRecord.DestinationAccountNumber;
	cout << "| " << setw(8) << left << TransferLogRecord.amount;
	cout << "| " << setw(10) << left << TransferLogRecord.srcBalanceAfter;
	cout << "| " << setw(10) << left << TransferLogRecord.destBalanceAfter;
	cout << "| " << setw(8) << left << TransferLogRecord.Username;
}
void clsTransferLogScreen::ShowTransferLogScreen()
{
	vector<clsBankClient::stTransferLogRecord>vec = clsBankClient::GetTransferLogList();
	string title = "\tTransfer Log List Screen";
	string subtitle = "\t    ("
		+ to_string(vec.size()) + 
		") Record" + (vec.size() > 1 ? "s" : "");
	_drawScreenHeader(title, subtitle);

	cout << setw(8) << left << "" << "\n\t_______________________________________________________";
	cout << "_________________________________________\n" << endl;

	cout << setw(8) << left << "" << "| " << left << setw(23) << "Date/Time";
	cout << "| " << left << setw(8) << "s.Acct";
	cout << "| " << left << setw(8) << "d.Acct";
	cout << "| " << left << setw(8) << "Amount";
	cout << "| " << left << setw(10) << "s.Balance";
	cout << "| " << left << setw(10) << "d.Balance";
	cout << "| " << left << setw(8) << "User";

	cout << setw(8) << left << "" << "\n\t_______________________________________________________";
	cout << "_________________________________________\n" << endl;
	if (vec.size() == 0)
	{
		cout << "\t\t\t\tNo Transfers Avaiable in thw system\n";
	}
	else
	{
		for (clsBankClient::stTransferLogRecord s:vec)
		{
			PrintTransferLogRecordLine(s);
			cout << endl;
		}
	}
	cout << setw(8) << left << "" << "\n\t_______________________________________________________";
	cout << "_________________________________________\n" << endl;
	putchar('\n');
	
}