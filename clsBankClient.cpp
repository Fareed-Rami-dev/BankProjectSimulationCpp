#include "clsBankClient.h"
#include "clsInputValidate.h";
#include "clsUtil.h";
#include <chrono>
#include <thread>
clsBankClient clsBankClient::_convertStringToClientObject(string Line, string delimeter)
{
    vector<string> vec;
    vec = clsString::splitStringIntoWordsAndStoreToVector(Line, delimeter);
    return clsBankClient(enMode::updateMode, vec[0], vec[1], vec[2], vec[3],
        vec[4], vec[5], stof(vec[6]));
}

clsBankClient clsBankClient::_getEmptyClientObject()
{
    return clsBankClient(enMode::emptyMode, "", "", "", "", "", "", 0.0f);
}

string clsBankClient::_convertClientObjectToString(clsBankClient c, string delimeter)
{
    string str = "";
    str += c.getFirstName() + delimeter;
    str += c.getLastName() + delimeter;
    str += c.getEmail() + delimeter;
    str += c.getPhone() + delimeter;
    str += c.getAccNum() + delimeter;
    str += c.getPinCode() + delimeter;
    str += to_string(c.getAccountBalance());
    return str;
}

vector<clsBankClient> clsBankClient::_LoadClientsInfoFromFile()
{
    vector<clsBankClient> vec;
    fstream f;
    f.open("Clients.txt", ios::in);
    if (f.is_open())
    {
        string line;
        while (getline(f, line))
        {
            clsBankClient z = clsBankClient::_convertStringToClientObject(line, "#//#");
            vec.push_back(z);
        }
        f.close();
    }
    return vec;
}

void clsBankClient::_SaveClientInfoToFile(vector<clsBankClient> m)
{
    fstream f;
    f.open("Clients.txt", ios::out); //overwrite mode
    if (f.is_open())
    {
        for (clsBankClient& client : m)
        {
            if (!client._markedForDeletion) {
                string line = clsBankClient::_convertClientObjectToString(client, "#//#");
                f << line << endl;
            }
        }
        f.close();
    }
}

void clsBankClient::_AddDataStringLineToFile(string dataLine)
{
    fstream f;
    f.open("Clients.txt", ios::app);
    if (f.is_open())
    {
        f << dataLine << endl;
        f.close();
    }
}

clsBankClient::clsBankClient(enMode e, string firstName, string LastName,
    string email, string phone, string accNum, string pinCode, float accBalance)
    : clsPerson(firstName, LastName, email, phone)
{
    _Mode = e;
    this->_accNum = accNum;
    this->_pinCode = pinCode;
    this->_accBalance = accBalance;
}

bool clsBankClient::isEmpty()
{
    return this->_Mode == enMode::emptyMode;
}

string clsBankClient::getAccNum() // read only property
{
    return this->_accNum;
}

void clsBankClient::setPinCode(string pin)
{
    this->_pinCode = pin;
}

string clsBankClient::getPinCode()
{
    return this->_pinCode;
}

void clsBankClient::setAccountBalance(float balance)
{
    this->_accBalance = balance;
}

float clsBankClient::getAccountBalance()
{
    return this->_accBalance;
}

//void clsBankClient::Print()
//{
//    cout << "Client Info:" << endl;
//    cout << "-------------------------------" << endl;
//    cout << "First Name:" << clsPerson::getFirstName() << endl;
//    cout << "Last Name: " << clsPerson::getLastName() << endl;
//    cout << "Full Name: " << clsPerson::getFullName() << endl;
//    cout << "Email: " << clsPerson::getEmail() << endl;
//    cout << "Phone: " << clsPerson::getPhone() << endl;
//    cout << "Account Number: " << this->_accNum << endl;
//    cout << "Pin Code: " << this->_pinCode << endl;
//    cout << "Balance: " << this->_accBalance << endl;
//    cout << "-------------------------------\n";
//}

clsBankClient clsBankClient::Find(string accNum)
{
    fstream file;
    file.open("Clients.txt", ios::in);
    if (file.is_open())
    {
        string line;
        while (getline(file, line))
        {
            clsBankClient c = _convertStringToClientObject(line, "#//#");
            if (accNum == c.getAccNum())
            {
                file.close();
                return c;
            }
        }
        file.close();
    }
    return _getEmptyClientObject();
}

clsBankClient clsBankClient::Find(string accNum, string pin)
{
    fstream f;
    f.open("Clients.txt", ios::in);
    if (f.is_open())
    {
        string line;
        while (getline(f, line))
        {
            clsBankClient c = _convertStringToClientObject(line, "#//#");
            if (accNum == c.getAccNum() && pin == c.getPinCode())
            {
                f.close();
                return c;
            }
        }
        f.close();
    }
    return _getEmptyClientObject();
}

bool clsBankClient::DoesClientExist(string accNum)
{
    clsBankClient m = clsBankClient::Find(accNum);
    return (!m.isEmpty());
}
clsBankClient::enSaveResults clsBankClient::Save()
{
    switch (this->_Mode)
    {
    case clsBankClient::enMode::emptyMode:
        return clsBankClient::enSaveResults::svFaildEmptyObject;
    case clsBankClient::enMode::updateMode:
    {
        _Update();
        return clsBankClient::enSaveResults::svSucceeded;
    }
    case clsBankClient::enMode::AddNewMode:
    {
        if (clsBankClient::DoesClientExist(this->_accNum))
        {
            return clsBankClient::enSaveResults::svFailedAccountNumExists;
        }
        else
        {
            _AddNew();
            //We need to set the mode to update after add new
            this->_Mode = clsBankClient::enMode::updateMode;
            return clsBankClient::enSaveResults::svSucceeded;
        }
        break; //extra 
    }
    default:
    {
        throw std::invalid_argument("Invalid Argument Passed");
    }
    }
}
void clsBankClient::_AddNew()
{
    _AddDataStringLineToFile(_convertClientObjectToString(*this,"#//#"));
}
void clsBankClient::addNewClient()
{
    string accNum = "";
    accNum = clsInputValidate::readString("Please Enter an account number for the new client\n");
    while (clsBankClient::DoesClientExist(accNum))
    {
        accNum = clsInputValidate::readString("Account Number is already used.. choose another one\n");
    }
    clsBankClient newClient = clsBankClient::GetAddNewClientObject(accNum);
    readClientInfo(newClient);
    clsBankClient::enSaveResults SaveResult;
    SaveResult = newClient.Save();
    switch (SaveResult)
    {
    case clsBankClient::enSaveResults::svSucceeded:
        {
        cout << "Account Added Successfully\n";
        newClient.Print();
        break;
        }
    case clsBankClient::enSaveResults::svFailedAccountNumExists:
    {
        cout << "Error: Account Not saved due to account number already used\n";
        break;
    }
    }

}
void clsBankClient::_Update() //after reading a new client object 
{ 
    vector<clsBankClient> vec;
    vec = clsBankClient::_LoadClientsInfoFromFile();
    for (clsBankClient& m : vec)
    {
        if (m.getAccNum() == (*this).getAccNum())
        {
            m = (*this);
            break;
        }
    }
    _SaveClientInfoToFile(vec);
}
void clsBankClient::updateClient()
{
    string accNum = "";
    accNum = clsInputValidate::readString("Please enter account number to update\n");
    while (!clsBankClient::DoesClientExist(accNum))
    {
        accNum = clsInputValidate::readString("Account number not found.. please enter again\n");

    }
    clsBankClient client = clsBankClient::Find(accNum);
    client.Print();
    cout << "\nUpdate Client Info" << endl;
    cout << "------------------------\n";
    readClientInfo(client);
    clsBankClient::enSaveResults SaveResult; // variable of type enum
    SaveResult = client.Save();
    switch (SaveResult)
    {
    case clsBankClient::enSaveResults::svSucceeded:
    {
        cout << "\nAccount Updated Successfully\n";
        cout << "Newly Updated Info:" << endl;
        client.Print();
        break;
    }
    case clsBankClient::enSaveResults::svFaildEmptyObject:
    {
        cout << "\nError: Account was not saved because it's Empty";
        break;
    }
    case clsBankClient::enSaveResults::svFailedAccountNumExists:
    {
        cout << "\nError account was not saved because account number is used!\n";
        break;
    }
    }
}
void clsBankClient::readClientInfo(clsBankClient &z)
{
    z.setFirstName(clsInputValidate::readString("Enter New First Name\n"));
    z.setLastName(clsInputValidate::readString("Enter New Last Name\n"));
    z.setEmail(clsInputValidate::readString("Enter New Email\n"));
    z.setPhone(clsInputValidate::readString("Enter New Phone\n"));
    z.setPinCode(clsInputValidate::readString("Enter New Pin Code\n"));
    z.setAccountBalance(clsInputValidate::readNumber<float>("Enter New Account Balance\n"));
}
clsBankClient clsBankClient::GetAddNewClientObject(string accountNum)
{
    return clsBankClient(enMode::AddNewMode, "", "", "", "", accountNum, "", 0);
}
void clsBankClient::deleteClient()
{
    string accNum = "";
    accNum = clsInputValidate::readString("Please enter account number that you want to delete\n");
    while (!clsBankClient::DoesClientExist(accNum))
    {
        accNum = clsInputValidate::readString("Account Numbwr doesn't exist.. please choose another one\n");
    }
    clsBankClient z = clsBankClient::Find(accNum);
    z.Print();
    cout << "------------------------\n";
    char choice = 'n';
    cout << "Do you want to delete the client? y/n\n";
    cin >> choice;
    if (choice == 'y')
    {
        if (z.MarkClientAccountForDeletion())
        {
            cout << "Client Deleted Successfully...\n";
            z.Print();
        }
        else
        {
            cout << "Error: Client was not deleted..\n";
        }
    }
    else
    {
        cout << "Deletion manuallay rejected...\n";
    }

}
bool clsBankClient::MarkClientAccountForDeletion()
{
    vector<clsBankClient> vec = clsBankClient::_LoadClientsInfoFromFile();
    bool marked = false;
    for (clsBankClient& c : vec)
    {
        if (c.getAccNum() == (*this).getAccNum())
        {
            c._markedForDeletion = true;
            marked = true;
        }
    }
    clsBankClient::_SaveClientInfoToFile(vec);
    *this = clsBankClient::_getEmptyClientObject();
    if (marked) {
        return true;
    }
    else return false;
}
void clsBankClient::showClientsList()
{
    vector<clsBankClient> vec =getClientsList();
    cout << "\n\t\t\t\t\tClint List(" << vec.size() << ")" << "client" << (vec.size() > 1) ? "s" : "";
    cout << "\n_______________________________________________________";
    cout << "_________________________________________\n" << endl;
    cout << "| " << left << setw(15) << "Account Number";
    cout << "| " << left << setw(20) << "Client Name";
    cout << "| " << left << setw(12) << "phone";
    cout << "| " << left << setw(20) << " Email";
    cout << "| " << left << setw(10) << "Pin Code";
    cout << "| " << left << setw(12) << "Balance";
    cout << "\n_______________________________________________________";
    cout << "_________________________________________\n" << endl;
    if (vec.size() == 0)
    {
        cout << "\t\t\t\tNo Client Avaiable in the system!\n";
    }
    else
    {
        for (clsBankClient& c : vec)
        {
            printClientRecordLine(c);
            cout << endl;
        }
    }
        cout << "\n_______________________________________________________";
    cout << "_________________________________________\n" << endl;
}
vector<clsBankClient> clsBankClient::getClientsList()
{
    return _LoadClientsInfoFromFile();
}
void clsBankClient::printClientRecordLine(clsBankClient Client)
{
    cout << "| " << setw(15) << left << Client.getAccNum();
    cout << "| " << setw(20) << left << Client.getFullName();
    cout << "| " << setw(12) << left << Client.getPhone();
    cout << "| " << setw(20) << left << Client.getEmail();
    cout << "| " << setw(10) << left << Client.getPinCode();
    cout << "| " << setw(12) << left << Client.getAccountBalance();
}
void clsBankClient::showTotalBalances()
{
    vector<clsBankClient> vec = clsBankClient::getClientsList();
    cout << "\n\t\t\t\t\tBalances List (" << vec.size() << ") Client(s).";
    cout << "\n_______________________________________________________";
    cout << "_________________________________________\n" << endl;
    cout << "| " << left << setw(15) << "Account Number";
    cout << "| " << left << setw(40) << "Client Name";
    cout << "| " << left << setw(12) << "Balance";
    double totalBalances = clsBankClient::getTotalBalances();
    if (vec.size() == 0)
    {
        cout << "\t\t\t\tNo Clients Available In the System!";
    }
    else
    {
        for (clsBankClient c : vec)
        {
            clsBankClient::PrintClientRecordBalanceLine(c);
            cout << endl;
        }
    }
    cout << "\n_______________________________________________________";
    cout << "_________________________________________\n" << endl;
    cout << "\t\t\t\t\t    Total Balances= " << totalBalances << endl;
    cout << "\t\t\t\t\t   ( " <<clsUtil::NumberToText(totalBalances) << ")";
}
double clsBankClient::getTotalBalances()
{
    vector<clsBankClient> vec = clsBankClient::getClientsList();
    double sum = 0;
    for (clsBankClient c : vec)
    {
        sum += c.getAccountBalance();
    }
    return sum;
}
void clsBankClient::PrintClientRecordBalanceLine(clsBankClient c)
{
    cout << "| " << setw(15) << left << c.getAccNum();
    cout << "| " << setw(40) << left << c.getFullName();
    cout << "| " << setw(12) << left << c.getAccountBalance();
}
void clsBankClient::Deposit(double amount)
{
    (*this)._accBalance += amount;
    Save();
}
bool clsBankClient::Withdraw(double amount)
{
    if (amount > ((*this).getAccountBalance()))
    {
          return false;
    }
    else {
        (*this)._accBalance -= amount;
        Save();
        return true;
    }
}
bool clsBankClient::Transfer(float amount, clsBankClient& dest,string username)
{
    if (amount > this->getAccountBalance())
    {
        return false;
    }
    else
    {
        Withdraw(amount);
        dest.Deposit(amount);
        _RegisterTransferLog(amount, dest, username);
        return true;
    }
}
void clsBankClient::_RegisterTransferLog(float amount, clsBankClient dest, string username)
{
    string str = _PrepareTransferLogRecord(amount, dest, username);
    fstream file;
    file.open("TransfersLog.txt", ios::out | ios::app);
    if (file.is_open())
    {
        file << str << endl;
        file.close();
    }
    else
    {
        throw std::ios_base::failure("Can't open file\n");
    }
}
string clsBankClient::_PrepareTransferLogRecord(float amount, clsBankClient dest, string username, string delimeter)
{
    string TransferLogRecord = "";
    TransferLogRecord += (clsDate::getSystemDateTimeString() + delimeter);
    TransferLogRecord += (this->getAccNum() + delimeter);
    TransferLogRecord += (dest.getAccNum() + delimeter);
    TransferLogRecord += (to_string(amount) + delimeter);
    TransferLogRecord += (to_string(this->getAccountBalance()) + delimeter);
    TransferLogRecord += (to_string(dest.getAccountBalance()) + delimeter);
    TransferLogRecord += username;
    return TransferLogRecord;
}
vector<clsBankClient::stTransferLogRecord> clsBankClient::GetTransferLogList()
{
    vector<stTransferLogRecord> vec;
    fstream file;
    file.open("TransfersLog.txt", ios::in);
    if (file.is_open())
    {
        string line; stTransferLogRecord TransferRecord;
        while (getline(file, line))
        {
            TransferRecord = _ConvertTransferLineToRecord(line);
            vec.push_back(TransferRecord);
        }
        file.close();
    }
    return vec;
}
clsBankClient::stTransferLogRecord clsBankClient::_ConvertTransferLineToRecord(string line, string delimeter)
{
    stTransferLogRecord TransferLogRecord;
    vector<string> vec = clsString::splitStringIntoWordsAndStoreToVector(line, "#//#");
    TransferLogRecord.DateTime = vec[0];
    TransferLogRecord.SourceAccountNumber = vec[1];
    TransferLogRecord.DestinationAccountNumber = vec[2];
    TransferLogRecord.amount = stof(vec[3]);
    TransferLogRecord.srcBalanceAfter = stof(vec[4]);
    TransferLogRecord.destBalanceAfter = stof(vec[5]);
    TransferLogRecord.Username = vec[6];
    return TransferLogRecord;
}
