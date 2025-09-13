#include "clsCurrency.h"
#include "clsString.h"
#include <fstream>
clsCurrency clsCurrency::_ConvertLineToCurrencyObject(string line, string delimter)
{
	vector<string> vec;
	vec = clsString::splitStringIntoWordsAndStoreToVector(line, delimter);
	return clsCurrency(enMode::UpdateMode, vec[0], vec[1], vec[2], stof(vec[3]));
}
string clsCurrency::_ConvertCurrencyObjectToString(clsCurrency c, string delimter)
{
	string str = "";
	str += (c.getCountry() + delimter);
	str += (c.getCurrencyCode() + delimter);
	str += (c.getCurrencyName() + delimter);
	str += (to_string(c.getRate()));
	return str;
}
vector<clsCurrency> clsCurrency::_LoadCurrenciesDataFromFile()
{
	vector<clsCurrency> vec;
	fstream file;
	file.open("Currencies.txt", ios::in);
	if (file.is_open())
	{
		string str;
		while (getline(file, str))
		{
			clsCurrency currency = _ConvertLineToCurrencyObject(str);
			vec.push_back(currency);
		}
		file.close();
	}
	return vec;
}
void clsCurrency::_SaveCurrencyDataToFile(vector<clsCurrency> vec)
{
	fstream file;
	file.open("Currencies.txt", ios::out);
	if (file.is_open())
	{
		for (clsCurrency& c : vec)
		{
			string str = _ConvertCurrencyObjectToString(c);
			file << str << endl;
		}
		file.close();
	}
}
clsCurrency clsCurrency::_GetEmptyCurrencyObject()
{
	return clsCurrency(enMode::EmptyMode, "", "", "", 0.0f);
}
clsCurrency::clsCurrency(enMode mode, string country, string currencyCode, string currencyName, float rate)
{
	this->_Mode = mode;
	this->_Country = country;
	this->_CurrencyCode = currencyCode;
	this->_CurrencyName = currencyName;
	this->_Rate = rate;
}
bool clsCurrency::isEmpty()
{
	return this->_Mode == enMode::EmptyMode;
}
string clsCurrency::getCountry()
{
	return _Country;
}
string clsCurrency::getCurrencyCode()
{
	return _CurrencyCode;
}
string clsCurrency::getCurrencyName()
{
	return _CurrencyName;
}
float clsCurrency::getRate()
{
	return _Rate;
}
clsCurrency clsCurrency::FindByCode(string sentCurrencyCode)
{  // return copy value
	/* text sent by reference.. modification gets reflected*/
	clsString::upperCaseAllEnglishLettersInAGivenString(sentCurrencyCode);
	fstream file;
	file.open("Currencies.txt", ios::in);
	if (file.is_open())
	{
		string line;
		while (getline(file, line))
		{
			clsCurrency c = _ConvertLineToCurrencyObject(line);
			if (c.getCurrencyCode() == sentCurrencyCode)
			{
				file.close();
				return c;
			}
		}
		file.close();
	}
	return _GetEmptyCurrencyObject();
}
clsCurrency clsCurrency::FindByCountry(string sentCountry)
{
	clsString::upperCaseAllEnglishLettersInAGivenString(sentCountry);
	fstream file;
	file.open("Currencies.txt", ios::in);
	if (file.is_open())
	{
		string line;
		while (getline(file, line))
		{
			clsCurrency c = _ConvertLineToCurrencyObject(line);
			string m = c.getCountry();
			clsString::upperCaseAllEnglishLettersInAGivenString(m);
			if (m== sentCountry)
			{
				file.close();
				return c;
			}
		}
		file.close();
	}
	return _GetEmptyCurrencyObject();
}
bool clsCurrency::DoesCurrencyExist(string currencyCode)
{
	clsCurrency c = clsCurrency::FindByCode(currencyCode);
	return (!c.isEmpty());
}
vector<clsCurrency> clsCurrency::GetCurrenciesList()
{
	return _LoadCurrenciesDataFromFile();
}
void clsCurrency::_PrintCurrency(clsCurrency Currency)
{
	cout << "\nCurrency Card:\n";
	cout << "_____________________________\n";
	cout << "\nCountry    : " << Currency.getCountry();
	cout << "\nCode       : " << Currency.getCurrencyCode();
	cout << "\nName       : " << Currency.getCurrencyName();
	cout << "\nRate(1$) = : " << Currency.getRate();
	cout << "\n_____________________________\n";
}
void clsCurrency::_Update()
{
	vector<clsCurrency> vec;
	vec = _LoadCurrenciesDataFromFile();
	for (clsCurrency& c : vec)
	{
		if ( (*this).getCurrencyCode() == c.getCurrencyCode() )
		{
			c = (*this);
			break;
		}
	}
	_SaveCurrencyDataToFile(vec);
}
void clsCurrency::UpdateRate(float r)
{
	this->_Rate = r;
	/* still we need to update the result
	in the file because till now the current 
	vector is updated but not the file 
	yet so we call _Update() method*/
	_Update();

}
float clsCurrency::ConvertToUSD(float amount)
{
	return amount / this->_Rate;
}
float clsCurrency::ConvertToOtherCurrency(float amount, clsCurrency C2)
{
	float amountInUSD = this->ConvertToUSD(amount);
	string m = C2.getCurrencyCode();
	clsString::upperCaseAllEnglishLettersInAGivenString(m);
	if (m == "USD")
	{
		return amountInUSD;
	}
	else
	{
		return (amountInUSD * (C2.getRate()));
	}
}