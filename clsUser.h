#pragma once
#include "clsPerson.h";
#include "clsDate.h";
#include <vector>
class clsUser : public clsPerson
{
private:
	enum enMode :int8_t 
	{emptyMode=0,updateMode=1,addNewMode=2};
	enMode _Mode;
	string _UserName;
	string _password;
	int32_t _permissions;
	bool _markedForDeletion = false;
	struct stLoginRegRecord;
	string _EncryptedPassword;
	static clsUser _ConvertStringToUserObject(string, string = "#//#");
	static string _ConvertUserObjectToString(clsUser, string = "#//#");
	static vector<clsUser> _LoadUsersDataFromFile();
	static void _SaveUserDataToFile(vector<clsUser>);
	void _Update();
	void _AddNew();
	void _AddDataStringLineToFile(string);
	static clsUser _GetEmptyUserObject();
	string _PrepareLoginRecord(string = "#//#");
public:
	clsUser(enMode, string, string, string, string, string, string, int);
	bool isEmpty();
	bool isMarkedForDeletion();
	void setUserName(string);
	string getUserName();
	void setPassword(string);
	string getPassword();
	void setPermissions(int32_t);
	int32_t getPermissions();
	static clsUser Find(string);
	static clsUser Find(string, string);
/* ENUM */
	enum enSaveResults:int8_t 
{svFailedEmptyObject=0,svSucceeded=1,svFaildUserExists=2};

	enSaveResults Save();
	static bool DoesUserExist(string);
	bool MarkUserForDeletionAndSave();
	static vector<clsUser> getUsersList();
	static clsUser getAddNewUserObject(string);
//	bool Delete();

	enum enPermissions {
		eAll = -1, pListClients = 1, pAddNewClient = 2, pDeleteClient = 4,
		pUpdateClients = 8, pFindClient = 16, pTranactions = 32, pManageUsers = 64
		, pShowLogInRegister = 128
	};
	struct stLoginRegisterRecord
	{
		string DateTime;
		string UserName;
		string Password;
		int32_t permissions;
	};
	bool CheckAccessPermission(enPermissions);
	void RegisterLogin();
	static vector<stLoginRegisterRecord> getLoginRegisterList();
	static stLoginRegisterRecord _ConvertLoginRegisterLineToRecord(string, string = "#//#");
	static string EncryptPassword(string);
};

