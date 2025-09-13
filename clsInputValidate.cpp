#include "clsInputValidate.h"
#include "clsDate.h"
#include <iostream>
#include <string>
#include <limits>
using namespace std;

template <typename T> T clsInputValidate::readNumber(string message)
{
    T num;
    cout << message << endl;
    while (!(cin >> num))
    {
        cout << "Invalid! Please enter a number:";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    return num;
}

char clsInputValidate::readOneCharacter(string message) {
    char x;
    cout << message << endl;
    while (!(cin >> x)) {
        cout << "Invalid! Please enter a character: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    return x;
}

char clsInputValidate::readY_or_N_only() {
    char x;
    while (true) {
        if (!(cin >> x)) {
            cout << "Invalid! Please enter Y or N: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }
        if (tolower(x) == 'y' || tolower(x) == 'n') break;
        cout << "Invalid! Please enter Y or N: ";
    }
    return x;
}

string clsInputValidate::readString(string message) {
    string text;
    cout << message << endl;
   getline(cin, text);
    while (text.empty()) {
        cout << message << endl;
        getline(cin, text);
    }
    return text;
}

bool clsInputValidate::checkIfOdd(int c) {
    return !(c % 2 == 0);
}

bool clsInputValidate::checkIfEven(int c) {
    return !(checkIfOdd(c));
}

template <typename T> bool clsInputValidate::isPositive(T num) {
    return num > 0;
}

template<typename T> bool clsInputValidate::isNonNegative(T num) {
    return num >= 0;
}

template <typename T> bool clsInputValidate::isNegative(T num) {
    return num < 0;
}

bool clsInputValidate::isUpperAlphabetical(char x) {
    return validateNumberInRange((int)x, 65, 90);
}

bool clsInputValidate::isLowerAlphabetical(char x) {
    return validateNumberInRange((int)x, 97, 122);
}

bool clsInputValidate::isAlphabetical(char x) {
    return (isLowerAlphabetical(x) || isUpperAlphabetical(x));
}

bool clsInputValidate::IsDateBetween(clsDate d, clsDate to, clsDate from)
{
    if (clsDate::isDate1AfterDate2(d, from) || clsDate::isDate1EqualsDate2(d, from))
    {
        if (clsDate::isDate1LessThanDate2(d, to) || clsDate::isDate1EqualsDate2(d, to))
        {
            return true;
        }
    }
    if (clsDate::isDate1AfterDate2(d, to) || clsDate::isDate1EqualsDate2(d, to))
    {
        if (clsDate::isDate1LessThanDate2(d, from) || clsDate::isDate1EqualsDate2(d, from))
        {
            return true;
        }
    }
    return false;
}

template <typename T> T clsInputValidate::readPositiveNumber(string message)
{
    T num;
    cout << message << endl;
    while ((!(cin >> num) || num <= 0))
    {
        cout << "Invalid! Please enter a positive number: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    return num;
}

template <typename T> void clsInputValidate::readThreeNumbers(T& n1, T& n2, T& n3)
{
    n1 = clsInputValidate::readNumber<T>("Enter a valid integer for number 1: ");
    n2 = clsInputValidate::readNumber<T>("Enter a valid integer for number 2: ");
    n3 = clsInputValidate::readNumber<T>("Enter a valid integer for number 3: ");
}

template<typename T> T clsInputValidate::readNumberInRange(T from, T to, string message)
{
    T num;
    cout << message << endl;
    while ((!(cin >> num)) || num<from || num>to)
    {
        cout << "Invalid! Please enter a number between " << from << " and " << to << ": ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    return num;
}

template<typename T> void clsInputValidate::readArrayOfSize100(T arr[], int& length)
{
    length = clsInputValidate::readNumberInRange<int>(1, 100, "Enter number of elements [1-100]\n");
    for (int i = 0; i < length; i++)
    {
        cout << "Element " << i + 1 << ": ";
        while (!(cin >> arr[i]))
        {
            cout << "Invalid! Please enter a number: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
}

template<typename T> bool clsInputValidate::validateNumberInRange(T num, T from, T to)
{
    return (num >= from && num <= to);
}

template <typename T> T clsInputValidate::readNonNegativeNumber(string message)
{
    T num;
    cout << message << endl;
    while ((!(cin >> num)) || num < 0)
    {
        cout << "Invalid! Please enter a non-negative number: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    return num;
}
bool clsInputValidate::isVowel(char s)
{
    switch (tolower(s))
    {
    case 'a': case 'e': case 'i':
    case 'o': case 'u':
        return true;
    default:
        return false;
    }
}
bool clsInputValidate::readBooleanValue(string message) {
    bool choice;
    cout << message << endl;
    while (!(cin >> choice)) {
        cout << "Invalid! Please enter 0 or 1: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    return choice;
}
// Explicit instantiations

template float clsInputValidate::readNumber<float>(string);
template int clsInputValidate::readNumber<int>(string);
template short clsInputValidate::readNumber<short>(string);
template double clsInputValidate::readNumber<double>(string);

template float clsInputValidate::readNumberInRange<float>(float, float, string);
template int clsInputValidate::readNumberInRange<int>(int, int, string);
template short clsInputValidate::readNumberInRange<short>(short, short, string);
template double clsInputValidate::readNumberInRange<double>(double, double, string);

template float clsInputValidate::readPositiveNumber<float>(string);
template int clsInputValidate::readPositiveNumber<int>(string);
template short clsInputValidate::readPositiveNumber<short>(string);
template double clsInputValidate::readPositiveNumber<double>(string);

template void clsInputValidate::readThreeNumbers<float>(float&, float&, float&);
template void clsInputValidate::readThreeNumbers<int>(int&, int&, int&);
template void clsInputValidate::readThreeNumbers<short>(short&, short&, short&);
template void clsInputValidate::readThreeNumbers<double>(double&, double&, double&);

template void clsInputValidate::readArrayOfSize100<int>(int[100], int&);
template void clsInputValidate::readArrayOfSize100<float>(float[100], int&);
template void clsInputValidate::readArrayOfSize100<double>(double[100], int&);
template void clsInputValidate::readArrayOfSize100<short>(short[100], int&);

template bool clsInputValidate::validateNumberInRange<float>(float, float, float);
template bool clsInputValidate::validateNumberInRange<int>(int, int, int);
template bool clsInputValidate::validateNumberInRange<short>(short, short, short);
template bool clsInputValidate::validateNumberInRange<double>(double, double, double);

template bool clsInputValidate::isPositive<float>(float);
template bool clsInputValidate::isPositive<int>(int);
template bool clsInputValidate::isPositive<short>(short);
template bool clsInputValidate::isPositive<double>(double);

template bool clsInputValidate::isNonNegative<float>(float);
template bool clsInputValidate::isNonNegative<int>(int);
template bool clsInputValidate::isNonNegative<short>(short);
template bool clsInputValidate::isNonNegative<double>(double);

template bool clsInputValidate::isNegative<float>(float);
template bool clsInputValidate::isNegative<int>(int);
template bool clsInputValidate::isNegative<short>(short);
template bool clsInputValidate::isNegative<double>(double);

template float clsInputValidate::readNonNegativeNumber<float>(string);
template int clsInputValidate::readNonNegativeNumber<int>(string);
template short clsInputValidate::readNonNegativeNumber<short>(string);
template double clsInputValidate::readNonNegativeNumber<double>(string);
