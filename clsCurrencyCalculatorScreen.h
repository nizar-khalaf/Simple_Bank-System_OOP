#pragma once

#include <iostream>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsCurrency.h"
#include "clsString.h"



using namespace std;


class clsCurrencyCalculatorScreen : protected clsScreen
{

private:

	static void _PrintCurrencyCard(clsCurrency Currency, string Message)
	{
		cout << endl << Message;
		cout << "\n________________________________________\n";
		cout << "Country       : " << Currency.GetCountry() << endl;
		cout << "Code          : " << Currency.GetCurrencyCode() << endl;
		cout << "Name          : " << Currency.GetCurrencyName() << endl;
		cout << "Rate          : " << Currency.GetRate();
		cout << "\n________________________________________\n";
	}

	static clsCurrency _GetCurrency(string Message)
	{
		string CurrencyFrom;

		cout << endl << Message;
		CurrencyFrom = clsInputValidate::ReadString();

		while (!clsCurrency::IsCurrencyExist(CurrencyFrom))
		{
			cout << "\nCurrency is not Found, Please try againe >> ";
			CurrencyFrom = clsInputValidate::ReadString();
		}

		clsCurrency Currency = clsCurrency::FindByCode(CurrencyFrom);

		return Currency;
	}

	static float _ReadAmount()
	{
		float Amount = 0;
		cout << "\nPlease, Enter Amount to Exchange >> ";
		Amount = clsInputValidate::ReadFloatPositiveNumber();

		return Amount;
	}

	static void _PrintCalculationsResult(float Amount, clsCurrency Currency1, clsCurrency Currency2)
	{
		_PrintCurrencyCard(Currency1, "Convert From: ");
		float AmountInUSD = Currency1.ConvertToUSD(Amount);

		cout << endl << Amount << " " << Currency1.GetCurrencyCode() << " = " << AmountInUSD << " USD\n";

		if (Currency2.GetCurrencyCode() == "USD")
		{
			return;
		}

		cout << "\nConverting from USD to: " << endl;

		_PrintCurrencyCard(Currency2, "To: ");

		float AmountInCurrency2 = Currency1.ConvertToOtherCurrency(Amount, Currency2);
		cout << endl << Amount << " " << Currency1.GetCurrencyCode() << " = " << AmountInCurrency2 << " " << Currency2.GetCurrencyCode();

	}

public:

	static void ShowCurrencyCalculatorScreen()
	{
		string Continue = "Y";

		while (Continue == "Y" || Continue == "YES")
		{		
			system("cls");
			 
			_DrawScreenHeader("\tCurrency Calculator Screen");

			clsCurrency Currency1 = _GetCurrency("Please, Enter Currency Code From >> ");

			clsCurrency Currency2 = _GetCurrency("Please, Enter Currency Code To >> ");

			float Amount = _ReadAmount();

			_PrintCalculationsResult(Amount, Currency1, Currency2);

			cout << "\n\nDo you want to perform another Calculation? Y/N >> ";
			cin >> Continue;
			Continue = clsString::UpperAllString(Continue);
		
		}
	}
};

