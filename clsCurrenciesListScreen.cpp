#include "clsCurrenciesListScreen.h"
#include <iomanip>
void clsCurrenciesListScreen::PrintCurrencyRecordLine(clsCurrency c)
{
	cout << setw(8) << left << "" << "| "
		<< setw(30) << left << c.getCountry();
	cout << "| " << setw(8) << left << c.getCurrencyCode();
	cout << "| " << setw(45) << left << c.getCurrencyName();
	cout << "| " << setw(10) << left << c.getRate();
}
void clsCurrenciesListScreen::showCurrenciesListScreen()
{
	vector<clsCurrency>vec = clsCurrency::GetCurrenciesList();
	string title = "\t  Currencies List Screen";
	string subtitle = "\t   (" + to_string(vec.size())
		+ ")" + (vec.size() > 1 ? "Curencies" : "Currency");
	_drawScreenHeader(title, subtitle);
	cout << setw(8) << left << "" << "\n\t_______________________________________________________";
	cout << "_______________________________________________\n" << endl;

	cout << setw(8) << left << "" << "| " << left << setw(30) << "Country";
	cout << "| " << left << setw(8) << "Code";
	cout << "| " << left << setw(45) << "Name";
	cout << "| " << left << setw(10) << "Rate/(1$)";
	cout << setw(8) << left << "" << "\n\t_______________________________________________________";
	cout << "_______________________________________________\n" << endl;
	if (vec.size() == 0)
	{
		cout << "\t\t\t\tNo Currencies Available In the System!";
	}
	else
	{
		for (clsCurrency& c : vec)
		{
			PrintCurrencyRecordLine(c);
			putchar('\n');
		}
	}
	cout << setw(8) << left << "" << "\n\t_______________________________________________________";
	cout << "_______________________________________________\n" << endl;

}