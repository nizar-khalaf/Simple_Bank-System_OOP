#pragma once

#include <iostream>
#include <string>
#include "clsString.h"
#include "clsDate.h"

using namespace std;


class clsInputValidate
{
	
public:

	static void ClearInputBuffer()
	{
		cin.clear();
		cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
	}

	static bool IsNumberBetween(short Number, short From, short To)
	{
		if (Number >= From && Number <= To)
			return true;
		else
			return false;
	}

	static bool IsNumberBetween(int Number, int From, int To)
	{
		if (Number >= From && Number <= To)
			return true;
		else
			return false;

	}

	static bool IsNumberBetween(float Number, float From, float To)
	{
		if (Number >= From && Number <= To)
			return true;
		else
			return false;
	}

	static bool IsNumberBetween(double Number, double From, double To)
	{
		if (Number >= From && Number <= To)
			return true;
		else
			return false;
	}

	static bool IsDateBetween(clsDate Date, clsDate From, clsDate To)
	{
		//Date>=From && Date<=To
		if ((clsDate::IsDate1AfterDate2(Date, From) || clsDate::IsDate1EqualDate2(Date, From))
			&&
			(clsDate::IsDate1BeforeDate2(Date, To) || clsDate::IsDate1EqualDate2(Date, To)))
		{
			return true;
		}

		//Date>=To && Date<=From
		if ((clsDate::IsDate1AfterDate2(Date, To) || clsDate::IsDate1EqualDate2(Date, To))
			&&
			(clsDate::IsDate1BeforeDate2(Date, From) || clsDate::IsDate1EqualDate2(Date, From)))
		{
			return true;
		}

		return false;
	}

	static int ReadIntNumber(string ErrorMessage = "\n[X] Invalid Number, Please enter again: ")
	{
		int Number = 0;
		while (!(cin >> Number)) 
		{
			ClearInputBuffer();
			cout << ErrorMessage;
		}
		return Number;
	}

	static int ReadIntPositiveNumber(string ErrorMessage = "\n[X] Invalid Number, Please enter a positive Number: ")
	{
		int Number = 0;
		while (!(cin >> Number) || Number <= 0)
		{
			ClearInputBuffer();
			cout << ErrorMessage;
		}
		return Number;
	}

	static float ReadFloatPositiveNumber(string ErrorMessage = "\n[X] Invalid Number, Please enter a positive Number: ")
	{
		float Number = 0;
		while (!(cin >> Number) || Number <= 0)
		{
			ClearInputBuffer();
			cout << ErrorMessage;
		}
		return Number;
	}

	static double ReadDblPositiveNumber(string ErrorMessage = "\n[X] Invalid Number, Please enter a positive Number: ")
	{
		double Number = 0;
		while (!(cin >> Number) || Number <= 0)
		{
			ClearInputBuffer();
			cout << ErrorMessage;
		}
		return Number;
	}

	static int ReadIntNumberBetween(int From, int To, string ErrorMessage = "\n[X] Number is not within range, Please enter again: ")
	{
		int Number = ReadIntNumber();

		while (!IsNumberBetween(Number, From, To))
		{
			cout << ErrorMessage;
			Number = ReadIntNumber();
		}
		return Number;
	}

	static short ReadShortNumberBetween(short From, short To, string ErrorMessage = "\n[X] Number is not within range, Please enter again: ")
	{
		short Number = ReadIntNumber();

		while (!IsNumberBetween(Number, From, To))
		{
			cout << ErrorMessage;
			Number = ReadIntNumber();
		}
		return Number;
	}

	static double ReadDblNumber(string ErrorMessage = "\n[X] Invalid Number, Please enter again: ")
	{
		double Number = 0;
		while (!(cin >> Number)) {
			ClearInputBuffer();
			cout << ErrorMessage;
		}
		return Number;
	}

	static double ReadDblNumberBetween(double From, double To, string ErrorMessage = "\n[X] Number is not within range, Please enter again: ")
	{
		double Number = ReadDblNumber();

		while (!IsNumberBetween(Number, From, To)) 
		{
			cout << ErrorMessage;
			Number = ReadDblNumber();
		}
		return Number;
	}

	static double ReadFloatNumber(string ErrorMessage = "Invalid Number, Enter again\n")
	{
		float Number;

		while (!(cin >> Number)) 
		{
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cout << ErrorMessage;
		}

		return Number;
	}

	static bool IsValideDate(clsDate Date)
	{
		return	clsDate::IsValidDate(Date);
	}

	static string ReadString()
	{
		string  S1 = "";

		// Usage of std::ws will extract allthe whitespace character
		getline(cin >> ws, S1);
		return S1;
	}

};


