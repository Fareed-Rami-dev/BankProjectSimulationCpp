#include "clsUtil.h"

unsigned long long int clsUtil::calculateFactorial(short n)
{
	while (!(clsInputValidate::validateNumberInRange<short>(n, 0, 65)))
	{
		std::cout << "Please enter a value [0,65] inclusive\n";
		std::cin >> n;
	}
	unsigned long long m = 1;
	for (int i = 1; i <= n; i++)
	{
		m *= i;
	}
	return m;
}

long long clsUtil::reverseNumber(int n)
{
	bool isNegative = false;
	if (n < 0)
		isNegative = true;
	long long copy = std::abs(static_cast<long long>(n));
	long long reversedNumber = 0;
	while (copy > 0)
	{
		reversedNumber = (reversedNumber * 10) + (copy % 10);
		copy /= 10;
	}
	return isNegative ? -1 * reversedNumber : reversedNumber;
}

double clsUtil::myAbs(double number)
{
	if (number < 0)
	{
		return -1 * number;
	}
	else
		return number;
}

double clsUtil::getAbsFractionalPart(double number)
{
	return std::abs(number - static_cast<int>(number));
}

int clsUtil::getIntegralPartOfNumber(double number)
{
	return static_cast<int>(number);
}

double clsUtil::myRound(double number)
{
	double absFractionPart = getAbsFractionalPart(number);
	int integerPartOfNumber = getIntegralPartOfNumber(number);
	if (absFractionPart == 0 || number == 0)
	{
		return number;
	}
	if (absFractionPart >= 0.500)
	{
		if (number > 0)
		{
			return (integerPartOfNumber + 1);
		}
		else
		{
			return integerPartOfNumber - 1;
		}
	}
	else
	{
		return integerPartOfNumber;
	}
}

double clsUtil::myFloor(double number)
{
	double fractionalPart = getAbsFractionalPart(number);
	if (fractionalPart == 0 || number == 0)
	{
		return number;
	}
	else
	{
		if (number > 0)
			return static_cast<int>(number);
		else
			return static_cast<int>(number) - 1;
	}
}

double clsUtil::myCeil(double number)
{
	double absFractionalPart = getAbsFractionalPart(number);
	if (number == 0 || absFractionalPart == 0)
	{
		return number;
	}
	else
	{
		if (number > 0)
			return static_cast<int>(number) + 1;
		else
			return static_cast<int>(number);
	}
}

double clsUtil::mySqrt(double num)
{
	if (num < 0)
		return std::numeric_limits<double>::quiet_NaN();
	else
		return std::pow(num, 0.5);
}

std::string clsUtil::generateEncryptedText(std::string text, short key)
{
	for (char& c : text)
	{
		c += key;
	}
	return text;
}

std::string clsUtil::generateDecryptedText(std::string text, short key)
{
	for (char& c : text)
	{
		c -= key;
	}
	return text;
}

std::vector<std::string> clsUtil::splitStringIntoWordsAndStoreToVector(std::string text, std::string delimeter)
{
	std::vector<std::string> strVector;
	size_t pos = 0;
	std::string sWord;
	while ((pos = text.find(delimeter)) != std::string::npos)
	{
		sWord = text.substr(0, pos);
		if (!sWord.empty())
		{
			strVector.push_back(sWord);
		}
		text.erase(0, pos + delimeter.length());
	}
	if (!text.empty())
	{
		strVector.push_back(text);
	}
	return strVector;
}

std::string clsUtil::Tabs(short NumberOfTabs)
{
	std::string str = "";
	for (short i = 1; i <= NumberOfTabs; i++)
	{
		str += '\t';
	}
	std::cout << str << std::flush;
	return str;
}

int clsUtil::generateRandomNumberInRange(int from, int to)
{
	if (from > to)
	{
		throw std::invalid_argument("Initial Value cannot be larger than the final value\n");
	}
	else
	{
		return (rand() % (to - from + 1) + from);
	}
}

char clsUtil::generateRandomCharacterBasedOnChoice(enCharType choice)
{
	switch (choice)
	{
	case enCharType::capitalLetter:
		return static_cast<char>(generateRandomNumberInRange(65, 90));
	case enCharType::smallLetter:
		return static_cast<char>(generateRandomNumberInRange(97, 122));
	case enCharType::specialCharacter:
		return static_cast<char>(generateRandomNumberInRange(33, 47));
	case enCharType::mixChars:
		return generateRandomCharacterBasedOnChoice(static_cast<enCharType>(generateRandomNumberInRange(1, 4)));
	case enCharType::digit:
	default:
		return static_cast<char>(generateRandomNumberInRange(48, 57));
	}
}

std::string clsUtil::generateOneWord(int segmentLength, enCharType choice)
{
	std::string word = "";
	for (short i = 1; i <= segmentLength; i++)
	{
		word += generateRandomCharacterBasedOnChoice(choice);
	}
	return word;
}

std::string clsUtil::generateOneKey(int segmentLength, int numberOfSegments, enCharType choice)
{
	std::string key = "";
	for (short i = 1; i <= numberOfSegments; i++)
	{
		key += generateOneWord(segmentLength, choice);
		if (i < numberOfSegments)
			key += '-';
	}
	return key;
}

void clsUtil::generateMultipleKeys(int numberOfKeys, short segmentLength, short numberOfSegments)
{
	const std::string str = "Enter 1 for all small letters password,2 for all captial letters password,3 for all digits password, 4 for Mixing Char password , 5 for all special characters password\n";
	enCharType choice = static_cast<enCharType>((clsInputValidate::readNumberInRange(1, 5, str)));

	while (!(clsInputValidate::validateNumberInRange<short>(segmentLength, 4, 32)))
	{
		std::cout << "Segment Length must be between 4 and 32 [inclusive]... please re-enter the value\n";
		std::cin >> segmentLength;
	}
	while (!(clsInputValidate::validateNumberInRange<short>(numberOfSegments, 4, 32)))
	{
		std::cout << "Number of Segments must be between 4 and 32 [inclusive]... please re-enter the value\n";
		std::cin >> numberOfSegments;
	}

	for (int i = 1; i <= numberOfKeys; i++)
	{
		printf_s("Key number: [%d]: ", i);
		std::cout << generateOneKey(segmentLength, numberOfSegments, choice) << std::endl;
	}
}

void clsUtil::fillVectorWithRandomIntegers(std::vector<int>& vec, int& length)
{
	while (length <= 0)
	{
		std::cout << "Length Parameter cannot be less than or equal to zero. Please enter a positive value\n";
		std::cin >> length;
	}
	if (!(vec.empty()))
	{
		vec.clear();
	}
	for (int i = 0; i < length; i++)
	{
		vec.push_back(generateRandomNumberInRange(1, 100));
	}
}

void clsUtil::fillIntegerArrayOfSize100From1ToN(int arr[100], int N_length)
{
	if (N_length < 0 || N_length > 100)
	{
		throw std::invalid_argument("Out of Boundaries! N_length must be between 0 and 100 inclusive.\n");
	}
	for (int i = 0; i < N_length; i++)
	{
		arr[i] = i + 1;
	}
}

void clsUtil::shuffleIntegerArrayElementsOfSize100(int arr[100], int length)
{
	if (length < 0 || length > 100)
		throw std::invalid_argument("Out Of Boundaries! Length must be between 0 and 100 inclusive.\n");
	for (int i = 0; i < length; i++)
	{
		swap(arr[generateRandomNumberInRange(0, length - 1)], arr[generateRandomNumberInRange(0, length - 1)]);
	}
}

void clsUtil::fillStringArrayOfSize100WithKeys(std::string arr[100], int length)
{
	if (length < 0 || length > 100)
	{
		throw std::invalid_argument("Out Of Boundaries! Length must be between 0 and 100 inclusive.\n");
	}
	const std::string str = "Enter 1 for all small letters password,2 for all captial letters password,3 for all digits password, 4 for Mixing Char password , 5 for all special characters password\n";
	short segmentLength, numberOfSegments;
	enCharType choice;

	segmentLength = clsInputValidate::readNumberInRange(4, 32, "Enter the segment length for the key [4,32] inclusive\n");
	numberOfSegments = clsInputValidate::readNumberInRange(4, 32, "Enter the number of segments for the key [4,32] inclusive\n");
	choice = static_cast<enCharType>(clsInputValidate::readNumberInRange(1, 5, str));

	for (int i = 0; i < length; i++)
	{
		arr[i] = generateOneKey(segmentLength, numberOfSegments, choice);
	}
}

void clsUtil::fillIntegerArrayOfSize100WithRandomNumbers(int arr[100], int length)
{
	if (length < 0 || length > 100)
		throw std::invalid_argument("Outside Matrix Boundaries! The process will be cancelled.\n");
	for (int i = 0; i < length; i++)
	{
		arr[i] = generateRandomNumberInRange(1, 100);
	}
}

void clsUtil::fillStringArrayOfSize100WithRandomWords(std::string arr[], int length, short wordLength, enCharType choice)
{
	if (length <= 0)
	{
		throw std::invalid_argument("Length Parameter value cannot be <=0\n");
	}
	for (int i = 0; i < length; i++)
	{
		std::string word = generateOneWord(wordLength, choice);
		arr[i] = word;
	}
}

void clsUtil::swap(std::string& s1, std::string& s2)
{
	std::string temp = s1;
	s1 = s2;
	s2 = temp;
}

void clsUtil::swap(int& n1, int& n2)
{
	int temp = n1;
	n1 = n2;
	n2 = temp;
}

void clsUtil::swap(double& n1, double& n2)
{
	double temp = n1;
	n1 = n2;
	n2 = temp;
}

void clsUtil::swap(clsDate& d1, clsDate& d2)
{
	clsDate temp = d1;
	d1 = d2;
	d2 = temp;
}

void clsUtil::Srand()
{
	srand(time(NULL));
}
	 string clsUtil::NumberToText(int Number)
	   {

		   if (Number == 0)
		   {
			   return "";
		   }

		   if (Number >= 1 && Number <= 19)
		   {
			   string arr[] = { "", "One","Two","Three","Four","Five","Six","Seven",
		   "Eight","Nine","Ten","Eleven","Twelve","Thirteen","Fourteen",
			 "Fifteen","Sixteen","Seventeen","Eighteen","Nineteen" };

			   return  arr[Number] + " ";

		   }

		   if (Number >= 20 && Number <= 99)
		   {
			   string arr[] = { "","","Twenty","Thirty","Forty","Fifty","Sixty","Seventy","Eighty","Ninety" };
			   return  arr[Number / 10] + " " + NumberToText(Number % 10);
		   }

		   if (Number >= 100 && Number <= 199)
		   {
			   return  "One Hundred " + NumberToText(Number % 100);
		   }

		   if (Number >= 200 && Number <= 999)
		   {
			   return   NumberToText(Number / 100) + "Hundreds " + NumberToText(Number % 100);
		   }

		   if (Number >= 1000 && Number <= 1999)
		   {
			   return  "One Thousand " + NumberToText(Number % 1000);
		   }

		   if (Number >= 2000 && Number <= 999999)
		   {
			   return   NumberToText(Number / 1000) + "Thousands " + NumberToText(Number % 1000);
		   }

		   if (Number >= 1000000 && Number <= 1999999)
		   {
			   return  "One Million " + NumberToText(Number % 1000000);
		   }

		   if (Number >= 2000000 && Number <= 999999999)
		   {
			   return   NumberToText(Number / 1000000) + "Millions " + NumberToText(Number % 1000000);
		   }

		   if (Number >= 1000000000 && Number <= 1999999999)
		   {
			   return  "One Billion " + NumberToText(Number % 1000000000);
		   }
		   else
		   {
			   return   NumberToText(Number / 1000000000) + "Billions " + NumberToText(Number % 1000000000);
		   }
	   }