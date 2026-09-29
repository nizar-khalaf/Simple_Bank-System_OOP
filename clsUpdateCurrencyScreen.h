#pragma once

#include <iostream>
#include "clsScreen.h"
#include "clsString.h"
#include "clsInputValidate.h"
#include "clsCurrency.h"

using namespace std;


class clsUpdateCurrencyScreen : protected clsScreen
{

private:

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

	static float _ReadNewCurrencyRate()
	{
		float NewRate = 0;

		cout << "\nUpdate Currency Rate :";
		cout << "\n________________________________________\n";
		cout << "\nEnter New Rate >> ";
		NewRate = clsInputValidate::ReadFloatNumber();

		return NewRate;
	}

public:

	static void ShowUpdateCurrencyScreen()
	{
		_DrawScreenHeader("\tUpdate Currency Screen");

		string CurrencyCode = "";

		cout << "\nPlease, Enter Currency Code >> ";
		CurrencyCode = clsInputValidate::ReadString();

		while (!clsCurrency::IsCurrencyExist(CurrencyCode))
		{
			cout << "\nCurrency is not Found, Please try againe >> ";
			CurrencyCode = clsInputValidate::ReadString();
		}

		clsCurrency Currency = clsCurrency::FindByCode(CurrencyCode);
		_PrintCurrency(Currency);

		string Answer = "";

		cout << "\nAre You sure you want to Update the Rate of this Currency? Y/N >> ";
		Answer = clsInputValidate::ReadString();
		Answer = clsString::UpperAllString(Answer);

		if (Answer == "YES" || Answer == "Y")
		{			 
			Currency.UpdateRate(_ReadNewCurrencyRate());

			cout << "\nCurrency Rate Updated Seccessfully.\n";
			_PrintCurrency(Currency);
		}
		else
		{
			cout << "\n[X] The Update was canceld." << endl;
		}
	}
};

