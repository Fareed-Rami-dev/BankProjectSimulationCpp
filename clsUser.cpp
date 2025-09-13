#include "clsUser.h"
#include "clsString.h";
#include "clsUtil.h";
#include <fstream>
clsUser clsUser::_ConvertStringToUserObject(string line, string delimeter)
{
	vector<string> vec = clsString::splitStringIntoWordsAndStoreToVector(line, delimeter);
	try
	{
		return clsUser(enMode::updateMode, vec[0], vec[1], vec[2]
			, vec[3], vec[4], clsUtil::generateDecryptedText(vec[5]), stoi(vec[6]));
	}
	catch (exception &c)
	{
		cout << c.what() << endl;
		return _GetEmptyUserObject();
	}
}
bool clsUser::MarkUserForDeletionAndSave()
{
	vector<clsUser> vec = clsUser::getUsersList();
	bool flagged = false;
	for (clsUser& c : vec)
	{
		if ((*this).getUserName() == c.getUserName())
		{
			c._markedForDeletion = true;
			flagged = true;
			break;
		}
	}
	_SaveUserDataToFile(vec);
	// free the contects of the current object
	(*this) = clsUser::_GetEmptyUserObject();
	if (flagged)
	{
		return true;
	}
	else
	{
		return false;
	}
}
string clsUser::_ConvertUserObjectToString(clsUser user, string delimeter)
{
	string str = "";
	str += user.getFirstName() + delimeter;
	str += user.getLastName() + delimeter;
	str += user.getEmail() + delimeter;
	str += user.getPhone() + delimeter;
	str += user.getUserName() + delimeter;
	//here we encypt store the encrypted Password not the real one.
	str += clsUtil::generateEncryptedText(user.getPassword()) + delimeter;
	str += to_string(user.getPermissions());
	return str;
}
vector<clsUser> clsUser::_LoadUsersDataFromFile()
{
	vector<clsUser> vec;
	fstream file;
	file.open("Users.txt", ios::in);
	if (file.is_open())
	{
		string str;
		while (getline(file, str))
		{
			clsUser m = _ConvertStringToUserObject(str);
			vec.push_back(m);
		}
		file.close();
		return vec;
	}
	return vec;
}
void clsUser::_SaveUserDataToFile(vector<clsUser>vec)
{
	fstream f;
	f.open("Users.txt", ios::out);
	if (f.is_open())
		for (clsUser m : vec)
		{
			if (m.isMarkedForDeletion() == false) {
				string str = _ConvertUserObjectToString(m);
				f << str << endl;
			}
	    }
	f.close();

}
void clsUser::_Update()
{
	vector<clsUser> vec;
	vec = clsUser::_LoadUsersDataFromFile();
	for (clsUser& c : vec)
	{
		//this function must be called
		// after *this has been modified (updated_
		if (c.getUserName() == (*this).getUserName())
		{
			c = *this;
			break;
		}
	}
	_SaveUserDataToFile(vec);
}
void clsUser::_AddNew()
{
	_AddDataStringLineToFile(_ConvertUserObjectToString(*this));
}
clsUser clsUser::_GetEmptyUserObject()
{
	return clsUser(enMode::emptyMode, "", "", "", "", "", "", 0);
}
clsUser::clsUser(enMode Mode, string fn, string ln
	, string email, string phone, string userName,
	string password, int permissions)
	:clsPerson(fn, ln, email, phone)
{
	this->_Mode = Mode;
	this->_UserName = userName;
	this->_password = password;
	this->_permissions = permissions;
}
bool clsUser::isEmpty()
{
	return (this->_Mode == enMode::emptyMode);
}
bool clsUser::isMarkedForDeletion()
{
	return (this->_markedForDeletion == true);
}
string clsUser::getUserName()
{
	return this->_UserName;
}
void clsUser::setPassword(string pass)
{
	this->_password = pass;
}
string clsUser::getPassword()
{
	return this->_password;
}
void clsUser::setPermissions(int32_t permissionKey)
{
	this->_permissions = permissionKey;
}
int32_t clsUser::getPermissions()
{
	return this->_permissions;
}
bool clsUser::DoesUserExist(string username)
{
	clsUser user = clsUser::Find(username);
	return (!user.isEmpty());
}
vector<clsUser> clsUser::getUsersList()
{
	return clsUser::_LoadUsersDataFromFile();
}
clsUser::enSaveResults clsUser::Save()
{
	switch (this->_Mode)
	{
	case clsUser::enMode::updateMode:
	{
		_Update();
		return enSaveResults::svSucceeded;
		break;
	}
	case clsUser::enMode::addNewMode:
	{
		if (clsUser::DoesUserExist(this->_UserName))
		{
			return clsUser::enSaveResults::svFaildUserExists;
		}
		else
		{
			_AddNew();
			// we need to set the mode to update after add new
			this->_Mode = clsUser::enMode::updateMode;
			return clsUser::enSaveResults::svSucceeded;
		}
		break;
	}
	}
}
clsUser clsUser::getAddNewUserObject(string userName)
{ 
	return clsUser(enMode::addNewMode, "", "", "", "", userName, "", 0);
}
void clsUser::setUserName(string username)
{
	this->_UserName = username;
}
 clsUser clsUser::Find(string UserName)
{
	fstream MyFile;
	MyFile.open("Users.txt", ios::in);

	if (MyFile.is_open())
	{
		string Line;
		while (getline(MyFile, Line))
		{
			clsUser User = _ConvertStringToUserObject(Line);
			if (User.getUserName() == UserName)
			{
				MyFile.close();
				return User;
			}
		}
		MyFile.close();
	}

	return _GetEmptyUserObject();
}

 clsUser clsUser::Find(string UserName, string Password)
 {
	 fstream MyFile;
	 MyFile.open("Users.txt", ios::in);//read Mode

	 if (MyFile.is_open())
	 {
		 string Line;
		 while (getline(MyFile, Line))
		 {
			 clsUser User = _ConvertStringToUserObject(Line);
			 if (User.getUserName() == UserName && (User.getPassword()) == Password)
			 {
				 MyFile.close();
				 return User;
			 }
		 }
		 MyFile.close();

	 }
	 return _GetEmptyUserObject();
 }
 void clsUser::_AddDataStringLineToFile(string dataline)
 {
	 fstream MyFile;
	 MyFile.open("Users.txt", ios::out | ios::app);
	 if (MyFile.is_open())
	 {
		 MyFile << dataline << endl;
		 MyFile.close();
	 }
 }
 bool clsUser::CheckAccessPermission(enPermissions Permission)
 {
	 if (this->_permissions == enPermissions::eAll)
	 {
		 return true;
	 }
	 if ((this->_permissions & Permission) == Permission)
	 {
		 return true;
	 }
	 else
	 {
		 return false;
	 }
 }
 string clsUser::_PrepareLoginRecord(string sepearator)
 {
	 string loginRecord = "";
	 loginRecord += (clsDate::getSystemDateTimeString() + sepearator);
	 loginRecord += ((*this).getUserName() + sepearator);
	 //here we encypt store the encrypted Password not the real one.
	 loginRecord += (clsUtil::generateEncryptedText((*this).getPassword()) + sepearator);
	 loginRecord += to_string((*this).getPermissions());
	 return loginRecord;
 }
 void clsUser::RegisterLogin()
 {
	 string str = _PrepareLoginRecord();
	 fstream file;
	 file.open("LoginRegister.txt", ios::out | ios::app);
	 if (file.is_open())
	 {
		 file << str << endl;
		 file.close();
	 }
 }
 vector<clsUser::stLoginRegisterRecord> clsUser::getLoginRegisterList()
 {
	 vector<clsUser::stLoginRegisterRecord> vec;
	 fstream file;
	 file.open("LoginRegister.txt", ios::in);
		 if (file.is_open())
		 {
			 string line;
			 while (getline(file, line))
			 {
				 stLoginRegisterRecord LoginRegisterRecord= _ConvertLoginRegisterLineToRecord(line);
				 vec.push_back(LoginRegisterRecord);
			 }
			 file.close();
	     }
		 return vec;
 }
 clsUser::stLoginRegisterRecord clsUser::_ConvertLoginRegisterLineToRecord(string line, string delimeter)
 {
	 clsUser::stLoginRegisterRecord r;
	 vector<string> vec = clsString::splitStringIntoWordsAndStoreToVector(line, delimeter);
	 r.DateTime = vec[0];
	 r.UserName = vec[1];
	 r.Password = clsUtil::generateDecryptedText(vec[2]);
	 r.permissions = stoi(vec[3]);
	 return r;
 }
 string clsUser::EncryptPassword(string password)
 {
	 return clsUtil::generateEncryptedText(password);
 }