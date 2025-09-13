#pragma once
#include <iostream>
#include <string>
#include <limits>
class clsDate;
using namespace std;

class clsInputValidate
{
  
public:
    static bool checkIfOdd(int c);
    static bool checkIfEven(int c);
    static bool isUpperAlphabetical(char x);
    static bool isLowerAlphabetical(char x);
    static bool isAlphabetical(char x);
    static bool isVowel(char s);
    static bool readBooleanValue(string message);
    static string readString(string message);
    static char readOneCharacter(string message);
    static char readY_or_N_only();
    static bool IsDateBetween(clsDate, clsDate, clsDate);
   template<typename T> static T readNumberInRange(T, T, string);
   template <typename T> static T readNumber(string);
   template <typename T> static T readPositiveNumber(string);
   template <typename T> static void readThreeNumbers(T&, T&, T&);
   template<typename T> static void readArrayOfSize100(T arr[100], int&);
   template<typename T> static bool validateNumberInRange(T, T, T);
   template<typename T> static bool isPositive(T);
   template<typename T> static bool isNonNegative(T);
   template<typename T> static bool isNegative(T);
   template<typename T> static T readNonNegativeNumber(string);
};