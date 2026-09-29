#pragma once

#include <iostream>
#include "clsCurrency.h"
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsString.h"

using namespace std;


class clsFindCurrencyScreen : protected clsScreen
{

private:

	static clsCurrency _FindByCode()
	{
		string CurrencyCode;
		
		cout << "\nPlease, Enter Currency Code >> ";
		CurrencyCode = clsInputValidate::ReadString();

		while (!clsCurrency::IsCurrencyExist(CurrencyCode))
		{
			cout << "\nCurrency is not Found, Please try againe >> ";
			CurrencyCode = clsInputValidate::ReadString();
		}

		return clsCurrency::FindByCode(CurrencyCode);
		
	}
	
	static clsCurrency _FindByCountry()
	{

		string CountryName;

		cout << "\nPlease, Enter Country Name >> ";
		CountryName = clsInputValidate::ReadString();

		while (!clsCurrency::IsCountryExist(CountryName))
		{
			cout << "\nCountry is not Found, Please try againe >> ";
			CountryName = clsInputValidate::ReadString();
		}

		return clsCurrency::FindByCountry(CountryName);
		
	}

	static void _PrintCurrency(clsCurrency Currency)
	{
		cout << "\nCurrency card :";
		cout << "\n________________________________________\n";
		cout << "Country       : " << Currency.GetCountry() << endl;
		cout << "Code          : " << Currency.GetCurrencyCode() << endl;
		cout << "Name          : " << Currency.GetCurrencyName() << endl;
		cout << "Rate          : " << Currency.GetRate();
		cout << "\n________________________________________\n";
	}

public:

	static void ShowFindCurrencyScreen()
	{
		_DrawScreenHeader("\tFind Currency Screen");

		short Answer;
		

		cout << "\nFind By: [1] Code or [2] Country >> ";
		Answer = clsInputValidate::ReadShortNumberBetween(1, 2);

		if (Answer == 1)
		{
			clsCurrency Currency1 = _FindByCode();

			if (!Currency1.IsEmpty())
			{
				cout << "\n[+] Currency Found\n";
			}
			else
			{
				cout << "\nCurrency Was not Found(\n";
			}

			_PrintCurrency(Currency1);

		}

		if (Answer == 2)
		{
			clsCurrency Currency2 = _FindByCountry();

			if (!Currency2.IsEmpty())
			{
				cout << "\n[+] Currency Found\n";
			}
			else
			{
				cout << "\nCurrency Was not Found(\n";
			}

			_PrintCurrency(Currency2);
		}	
		
		
		


		

		
	}
};

