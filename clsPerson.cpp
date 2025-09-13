#include "clsPerson.h"
clsPerson::clsPerson(string firstName, string lastName, string email, string phone)
{
    this->_firstName = firstName;
    this->_lastName = lastName;
    this->_email = email;
    this->_phone = phone;
}

void clsPerson::setFirstName(string fn)
{
    _firstName = fn;
}

string clsPerson::getFirstName()
{
    return _firstName;
}

void clsPerson::setLastName(string ln)
{
    _lastName = ln;
}

string clsPerson::getLastName()
{
    return _lastName;
}

void clsPerson::setEmail(string email)
{
    _email = email;
}

string clsPerson::getEmail()
{
    return _email;
}

void clsPerson::setPhone(string phoneNum)
{
    _phone = phoneNum;
}

string clsPerson::getPhone()
{
    return _phone;
}

string clsPerson::getFullName()
{
    return _firstName + " " + _lastName;
}

void clsPerson::Print()
{
    cout << "Info" << endl;
    cout << "\n-----------------------" << endl;
    cout << "First Name: " << _firstName << endl;
    cout << "Last Name: " << _lastName << endl;
    cout << "Full Name: " << getFullName() << endl;
    cout << "Email: " << _email << endl;
    cout << "Phone: " << _phone << endl;
    cout << "\n---------------------------\n";
}