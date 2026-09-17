#pragma once

#include <iostream>
#include "clsScreen.h"
#include "clsBankClient.h"
#include "clsInputValidate.h"
#include <iomanip>


using namespace std;


class clsAddNewClientScreen : protected clsScreen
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

	static void _ReadClientInfo(clsBankClient& Client)
	{
		cout << "\nEnter First Name >> ";
		Client.FirstName = clsInputValidate::ReadString();

		cout << "\nEnter Last Name >> ";
		Client.LastName = clsInputValidate::ReadString();

		cout << "\nEnter E-Mail >> ";
		Client.Email = clsInputValidate::ReadString();

		cout << "\nEnter Phone >> ";
		Client.Phone = clsInputValidate::ReadString();

		cout << "\nEnter PIN Code >> ";
		Client.PinCode = clsInputValidate::ReadString();

		cout << "\nEnter Account Balance >> ";
		Client.AccountBalance = clsInputValidate::ReadFloatNumber();

	}

public: 

	static void AddNewClient()
	{

		if (!CheckAccessRigths(clsUser::enMainMenuPermissions::pAddNewClient))
		{
			return;     // this will exit the function and it will not continue
		}

		_DrawScreenHeader("\t  Add New Client Screen");

		string AccountNumber = "";

		cout << "\nPlease Enter Account Number >> ";
		AccountNumber = clsInputValidate::ReadString();

		while (clsBankClient::IsClientExist(AccountNumber))
		{
			cout << "\nAccount Number is already Used, please choose another one >> ";
			AccountNumber = clsInputValidate::ReadString();
		}

		clsBankClient NewClient = clsBankClient::GetAddNewClientObject(AccountNumber);

		_ReadClientInfo(NewClient);

		clsBankClient::enSaveResults SaveResult;

		SaveResult = NewClient.Save();

		switch (SaveResult)
		{
		case clsBankClient::enSaveResults::svSucceeded:
		{
			cout << "\n[+] Account Added Successfully.\n";
			_PrintClient(NewClient);
			break;
		}
		case clsBankClient::enSaveResults::svFaildEmptyObject:
		{
			cout << "\n[X] Error Account was not saved because it's Empty.\n";
			break;
		}
		case clsBankClient::enSaveResults::svFaildAccountNumberExists:
		{
			cout << "\n[X] Error account was not saved because account number in used!\n";
			break;
		}

		}
	}

};

