#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <fstream>
using namespace std;
#include "clsString.h"
#include "clsPerson.h"
class clsBankClient : public clsPerson
{
protected:
	enum enMode { emptyMode = 0, updateMode = 1, AddNewMode = 2 };
public:
	
	enum enSaveResults { svFaildEmptyObject = 0, svSucceeded = 1 ,svFailedAccountNumExists=2};
private:

	enMode _Mode;
	string _accNum;
	string _pinCode;
	float _accBalance;
	bool _markedForDeletion = false;
	static clsBankClient _convertStringToClientObject(string Line, string delimeter);
	static clsBankClient _getEmptyClientObject();
	static string _convertClientObjectToString(clsBankClient c, string delimeter);
	static vector<clsBankClient> _LoadClientsInfoFromFile();
	static void _SaveClientInfoToFile(vector<clsBankClient> m);
	void _AddDataStringLineToFile(string dataLine);
	void _Update();
	void _RegisterTransferLog(float, clsBankClient, string);
	string _PrepareTransferLogRecord(float, clsBankClient, string, string = "#//#");
	struct stTransferLogRecord; //forward declaration
	static stTransferLogRecord _ConvertTransferLineToRecord(string, string = "#//#");

public:

	clsBankClient(enMode e, string firstName, string LastName,
		string email, string phone, string accNum, string pinCode, float accBalance);

	bool isEmpty();
	string getAccNum();
	void setPinCode(string pin);
	string getPinCode();
	void setAccountBalance(float balance);
	float getAccountBalance();
	//void Print();

	static clsBankClient Find(string accNum);
	static clsBankClient Find(string accNum, string pin);
	static bool DoesClientExist(string accNum);
	enSaveResults Save();
	
	void updateClient();
	void readClientInfo(clsBankClient &);
	static clsBankClient GetAddNewClientObject(string);
	void _AddNew();
	void addNewClient();
	void deleteClient();
	bool MarkClientAccountForDeletion();
	 void showClientsList();
	static vector<clsBankClient> getClientsList();
	void printClientRecordLine(clsBankClient c);
	void showTotalBalances();
	static double getTotalBalances();
	void  PrintClientRecordBalanceLine(clsBankClient);
	void Deposit(double);
	bool Withdraw(double);
	bool Transfer(float, clsBankClient&,string);
	
	struct stTransferLogRecord
	{
		string DateTime;
		string SourceAccountNumber;
		string DestinationAccountNumber;
		float amount;
		float srcBalanceAfter;
		float destBalanceAfter;
		string Username;
	};
	 
	static vector<stTransferLogRecord> GetTransferLogList();

};