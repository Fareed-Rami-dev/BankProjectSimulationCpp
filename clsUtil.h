#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <cmath>
#include <limits>
#include <stdexcept>
#include <cstdlib>
#include <ctime>
#include "clsDate.h"
#include "clsInputValidate.h";
enum enCharType
{
	smallLetter = 1,
	capitalLetter = 2,
	digit = 3,
	mixChars = 4,
	specialCharacter = 5
};

class clsUtil
{
public:
	clsUtil() = default;

	static unsigned long long int calculateFactorial(short n);
	static long long reverseNumber(int n);
	static double myAbs(double number);
	static double getAbsFractionalPart(double number);
	static int getIntegralPartOfNumber(double number);
	static double myRound(double number);
	static double myFloor(double number);
	static double myCeil(double number);
	static double mySqrt(double num);

	static std::string generateEncryptedText(std::string, short=2);
	static std::string generateDecryptedText(std::string, short=2);
	static std::vector<std::string> splitStringIntoWordsAndStoreToVector(std::string text, std::string delimeter);
	static std::string Tabs(short NumberOfTabs);

	static int generateRandomNumberInRange(int from, int to);
	static char generateRandomCharacterBasedOnChoice(enCharType choice);
	static std::string generateOneWord(int segmentLength, enCharType choice);
	static std::string generateOneKey(int segmentLength, int numberOfSegments, enCharType choice);
	static void generateMultipleKeys(int numberOfKeys, short segmentLength, short numberOfSegments);

	static void fillVectorWithRandomIntegers(std::vector<int>& vec, int& length);
	static void fillIntegerArrayOfSize100From1ToN(int arr[100], int N_length);
	static void shuffleIntegerArrayElementsOfSize100(int arr[100], int length);
	static void fillStringArrayOfSize100WithKeys(std::string arr[100], int length);
	static void fillIntegerArrayOfSize100WithRandomNumbers(int arr[100], int length);
	static void fillStringArrayOfSize100WithRandomWords(std::string arr[], int length, short wordLength, enCharType choice);

	static void swap(std::string& s1, std::string& s2);
	static void swap(int& n1, int& n2);
	static void swap(double& n1, double& n2);
	static void swap(clsDate& d1, clsDate& d2);

	static void Srand();
	static string NumberToText(int);
};