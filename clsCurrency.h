#pragma once
#include "clsString.h";
#include <vector>
class clsCurrency
{
private:
	enum enMode {
		EmptyMode = 0, UpdateMode = 1
	};
	enMode _Mode;
	string _Country;
	string _CurrencyCode;
	string _CurrencyName;
	float _Rate;
	static clsCurrency _ConvertLineToCurrencyObject(string, string = "#//#");
	static string _ConvertCurrencyObjectToString(clsCurrency, string = "#//#");
	static vector<clsCurrency> _LoadCurrenciesDataFromFile();
	static void _SaveCurrencyDataToFile(vector<clsCurrency>);
	void _Update();
	static clsCurrency _GetEmptyCurrencyObject();
	static void _PrintCurrency(clsCurrency);
public:
	clsCurrency(enMode, string, string, string, float);
	bool isEmpty();
	string getCountry();
	string getCurrencyCode();
	string getCurrencyName();
	void UpdateRate(float);
	float getRate();
	static clsCurrency FindByCode(string);
	static clsCurrency FindByCountry(string);
	static bool DoesCurrencyExist(string);
	static vector<clsCurrency> GetCurrenciesList();
	float ConvertToUSD(float);
	float ConvertToOtherCurrency(float, clsCurrency);
};

