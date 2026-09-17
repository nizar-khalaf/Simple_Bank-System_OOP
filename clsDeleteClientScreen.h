#pragma once

#include <iostream>
#include "clsScreen.h"
#include "clsPerson.h"
#include "clsBankClient.h"
#include "clsInputValidate.h"

using namespace std;


class clsDeleteClientScreen : protected clsScreen
{

private:

	static void _PrintClient(clsBankClient Client)
	{
		cout << "\nClient Card:";
		cout << "\n______________________________________";
		cout << "\nFirst Name   : " << Client.FirstName;
		cout << "\nLast Name    : " << Client.LastName;
		cout << "\nFull Name   : " << Client.FullName();
		cout << "\nEmail       : " << Client.Email;
		cout << "\nPhone       : " << Client.Phone;
		cout << "\nAcc. Number : " << Client.AccountNumber();
		cout << "\nPassword    : " << Client.PinCode;
		cout << "\nBalance     : " << Client.AccountBalance;
		cout << "\n______________________________________\n";

	}

public:

	static void ShowDeleteClientScreen()
	{

		if (!CheckAccessRigths(clsUser::enMainMenuPermissions::pDeleteClient))
		{
			return;     // this will exit the function and it will not continue
		}

		_DrawScreenHeader("\tDelete Client Screen");

		string AccountNumber = "";
		string Answer = "no";

		cout << "\nPlease Enter Client Account Number >> ";
		AccountNumber = clsInputValidate::ReadString();

		while (!clsBankClient::IsClientExist(AccountNumber))
		{
			cout << "\nAcoount Number is not found, please choose another one >> ";
			AccountNumber = clsInputValidate::ReadString();
		}

		clsBankClient Client1 = clsBankClient::Find(AccountNumber);
		_PrintClient(Client1);


		cout << "\n\nAre you sure you want delete this Client? Y/N >> ";
		cin >> Answer;

		Answer = clsString::LowerAllString(Answer);

		if (Answer == "y" || Answer == "Yes")
		{
			if (Client1.Delete())
			{
				cout << "\nClient Deleted Seccessfully.\n";
				_PrintClient(Client1);
			}
			else
			{
				cout << "\nError Client Was not Deleted\n.";
			}
		}
	}

};

