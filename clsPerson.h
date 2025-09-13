#ifndef CLSPERSON_H
#define CLSPERSON_H

#include <iostream>
#include <string>
using namespace std;

class clsPerson
{
private:
    string _firstName;
    string _lastName;
    string _email;
    string _phone;

public:
    clsPerson(string firstName, string lastName, string email, string phone);

    void setFirstName(string fn);
    string getFirstName();

    void setLastName(string ln);
    string getLastName();

    void setEmail(string email);
    string getEmail();

    void setPhone(string phoneNum);
    string getPhone();

    string getFullName();
    void Print();
};

#endif