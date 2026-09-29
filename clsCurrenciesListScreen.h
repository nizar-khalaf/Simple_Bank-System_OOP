#pragma once

#include <iostream>
#include "clsScreen.h"
#include "clsCurrency.h"
#include <iomanip>

using namespace std;


class clsCurrenciesListScreen : protected clsScreen
{

private:

	static void _PrintCurrenciesList(clsCurrency CurrenciesList)
	{
		cout << setw(8) << left << "" << "| " << setw(35) << left << CurrenciesList.GetCountry();
		cout << "| " << setw(8) << left << CurrenciesList.GetCurrencyCode();
		cout << "| " << setw(42) << left << CurrenciesList.GetCurrencyName();
		cout << "| " << setw(10) << left << CurrenciesList.GetRate() << setw(1) << left << "" << "|";
	}

public:

	static void ShowCurrenciesListScreen()
	{
        vector <clsCurrency> vCurrencies = clsCurrency::GetCurrenciesList();
        string Title = "\t  Currencies List Screen";
        string SubTitle = "\t    (" + to_string(vCurrencies.size()) + ") Currencies";

        _DrawScreenHeader(Title, SubTitle);


        cout << setw(8) << left << "" << "\n\t_______________________________________________________";
        cout << "__________________________________________________\n" << endl;

        cout << setw(8) << left << "" << "| " << left << setw(35) << "Country";
        cout << "| " << left << setw(8) << "Code";
        cout << "| " << left << setw(42) << "Name";
        cout << "| " << left << setw(10) << "Rate ($)";

        cout << setw(8) << left << "" << "\n\t_______________________________________________________";
        cout << "__________________________________________________\n" << endl;

        if (vCurrencies.size() == 0)
        {
            cout << "\t\t\t\tNo Currencies Available In the System!";
        }
        else
        {
            for (clsCurrency Currency : vCurrencies)
            {
                _PrintCurrenciesList(Currency);
                cout << endl;
            }

            cout << setw(8) << left << "" << "\n\t_______________________________________________________";
            cout << "__________________________________________________\n" << endl;
        }
	}

};

