#pragma once

#include <iostream>
#include "clsScreen.h"
#include "clsString.h"
#include "clsUser.h"
#include "clsInputValidate.h"

using namespace std;


class clsUpdateUserScreen : protected clsScreen
{

private: 

	static void _ReadUserInfo(clsUser& User)
	{
		cout << "\nEnter First Name: ";
		User.FirstName = clsInputValidate::ReadString();

		cout << "\nEnter Last Name: ";
		User.LastName = clsInputValidate::ReadString();

		cout << "\nEnter Email: ";
		User.Email = clsInputValidate::ReadString();

		cout << "\nEnter Phone: ";
		User.Phone = clsInputValidate::ReadString();

		cout << "\nEnter Password: ";
		User.Password = clsInputValidate::ReadString();

		cout << "\nEnter Permission: ";
		User.Permissions = _ReadPermissionsToSet();
	}

	static int _ReadPermissionsToSet()
	{
		int Permission = 0;
		string Answer = "";

		cout << "\n[+] Do You want to give full Access? Y/N ";
		getline(cin, Answer);

		Answer = clsString::LowerAllString(Answer);

		if (Answer == "yes" || Answer == "y")
		{
			return -1;
		}

		cout << "\n[+] Do You want to give Access to: \n";

		cout << "\n[+] Show Client List? y/n? ";
		cin >> Answer;
		Answer = clsString::LowerAllString(Answer);

		if (Answer == "yes" || Answer == "y")
		{
			Permission += clsUser::enMainMenuPermissions::pShowClientList;
		}

		cout << "\n[+] Add New Client? y/n? ";
		cin >> Answer;
		Answer = clsString::LowerAllString(Answer);

		if (Answer == "yes" || Answer == "y")
		{
			Permission += clsUser::enMainMenuPermissions::pAddNewClient;
		}

		cout << "\n[+] Delete Client? y/n? ";
		cin >> Answer;
		Answer = clsString::LowerAllString(Answer);

		if (Answer == "yes" || Answer == "y")
		{
			Permission += clsUser::enMainMenuPermissions::pDeleteClient;
		}

		cout << "\n[+] Update Client? y/n? ";
		cin >> Answer;
		Answer = clsString::LowerAllString(Answer);

		if (Answer == "yes" || Answer == "y")
		{
			Permission += clsUser::enMainMenuPermissions::pUpdateClientInfo;
		}

		cout << "\n[+] Find Client? y/n? ";
		cin >> Answer;
		Answer = clsString::LowerAllString(Answer);

		if (Answer == "yes" || Answer == "y")
		{
			Permission += clsUser::enMainMenuPermissions::pFindClient;
		}

		cout << "\n[+] Transactions? y/n? ";
		cin >> Answer;
		Answer = clsString::LowerAllString(Answer);

		if (Answer == "yes" || Answer == "y")
		{
			Permission += clsUser::enMainMenuPermissions::pTransactions;
		}

		cout << "\n[+] Manage Users? y/n? ";
		cin >> Answer;
		Answer = clsString::LowerAllString(Answer);

		if (Answer == "yes" || Answer == "y")
		{
			Permission += clsUser::enMainMenuPermissions::pManageUsers;
		}

		return Permission;
	}

	static void _PrintUser(clsUser User)
	{
		cout << "\nUser Card:";
		cout << "\n______________________________________";
		cout << "\nFirst Name       : " << User.FirstName;
		cout << "\nLast Name        : " << User.LastName;
		cout << "\nFull Name       : " << User.FullName();
		cout << "\nEmail		: " << User.Email;
		cout << "\nPhone		: " << User.Phone;
		cout << "\nUser Name	: " << User.UserName;
		cout << "\nPassword        : " << User.Password;
		cout << "\nPermissions     : " << User.Permissions;
		cout << "\n______________________________________\n";

	}

public:

	static void ShowUpdateUserScreen()
	{
		_DrawScreenHeader("\tUpdate User Screen");

		string UserName = "";
		string Answer = "no";

		cout << "\nPlease Enter User Name >> ";
		UserName = clsInputValidate::ReadString();

		while (!clsUser::IsUserExist(UserName))
		{
			cout << "\nUser not found, please choose another one >> ";
			UserName = clsInputValidate::ReadString();
		}

		clsUser User = clsUser::Find(UserName);

		if (User.UserName == "Admin")
		{
			cout << "\n[X] You cannot Update The Admin.\n";
			return;
		}
		else
		{
			_PrintUser(User);
		}

		cout << "\nAre you sure, you want Update this User? y/n >> ";
		Answer = clsInputValidate::ReadString();

		Answer = clsString::LowerAllString(Answer);

		if (Answer == "y" || Answer == "yes")
		{
			_ReadUserInfo(User);

			clsUser::enSaveResults SaveResult;

			SaveResult = User.Save();

			switch (SaveResult)
			{
			case clsUser::enSaveResults::svSucceeded:
			{
				cout << "\nUser Update Successfully.\n";
				_PrintUser(User);
				break;
			}
			case clsUser::enSaveResults::svFaildEmptyObject:
			{
				cout << "\nError User was not saved because it's Empty.\n";
				break;
			}

			}
			
		}

	}
		
	
};

