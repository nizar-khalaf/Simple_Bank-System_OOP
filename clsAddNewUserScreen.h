#pragma once

#include <iostream>
#include <vector>
#include "clsScreen.h"
#include "clsString.h"
#include <string>
#include "clsUser.h"
#include "clsInputValidate.h"



using namespace std;


class clsAddNewUserScreen : protected clsScreen
{

private:

	static void _ReadUserInfo(clsUser& User)
	{
	
		cout << "\nEnter First Name >> ";
		User.FirstName = clsInputValidate::ReadString();

		cout << "\nEnter Last Name >> ";
		User.LastName = clsInputValidate::ReadString();

		cout << "\nEnter Email >> ";
		User.Email = clsInputValidate::ReadString();

		cout << "\nEnter Phone >> ";
		User.Phone = clsInputValidate::ReadString();

		cout << "\nEnter Password >> ";
		User.Password = clsInputValidate::ReadString();

		cout << "\nEnter Permission >> ";
		User.Permissions = _ReadPermissionsToSet();
	}

	static int _ReadPermissionsToSet()
	{
		int Permission = 0;
		string Answer = "";

		cout << "\n[+] Do You want to give full Access? Y/N >> ";
		getline(cin, Answer);

		Answer = clsString::LowerAllString(Answer);

		if (Answer == "yes" || Answer == "y")
		{
			return -1;
		}

		cout << "\n[+] Do You want to give Access to: \n";

		cout << "\n[+] Show Client List? y/n >> ";
		cin >> Answer;
		Answer = clsString::LowerAllString(Answer);

		if (Answer == "yes" || Answer == "y")
		{
			Permission += clsUser::enMainMenuPermissions::pShowClientList;
		}

		cout << "\n[+] Add New Client? y/n >> ";
		cin >> Answer;
		Answer = clsString::LowerAllString(Answer);

		if (Answer == "yes" || Answer == "y")
		{
			Permission += clsUser::enMainMenuPermissions::pAddNewClient;
		}

		cout << "\n[+] Delete Client? y/n >> ";
		cin >> Answer;
		Answer = clsString::LowerAllString(Answer);

		if (Answer == "yes" || Answer == "y")
		{
			Permission += clsUser::enMainMenuPermissions::pDeleteClient;
		}

		cout << "\n[+] Update Client? y/n >> ";
		cin >> Answer;
		Answer = clsString::LowerAllString(Answer);

		if (Answer == "yes" || Answer == "y")
		{
			Permission += clsUser::enMainMenuPermissions::pUpdateClientInfo;
		}

		cout << "\n[+] Find Client? y/n >> ";
		cin >> Answer;
		Answer = clsString::LowerAllString(Answer);

		if (Answer == "yes" || Answer == "y")
		{
			Permission += clsUser::enMainMenuPermissions::pFindClient;
		}

		cout << "\n[+] Transactions? y/n >> ";
		cin >> Answer;
		Answer = clsString::LowerAllString(Answer);

		if (Answer == "yes" || Answer == "y")
		{
			Permission += clsUser::enMainMenuPermissions::pTransactions;
		}

		cout << "\n[+] Manage Users? y/n >> ";
		cin >> Answer;
		Answer = clsString::LowerAllString(Answer);

		if (Answer == "yes" || Answer == "y")
		{
			Permission += clsUser::enMainMenuPermissions::pManageUsers;
		}

		cout << "\n[+] Login Register? >> y/n";
		cin >> Answer;
		Answer = clsString::LowerAllString(Answer);

		if (Answer == "yes" || Answer == "y")
		{
			Permission += clsUser::enMainMenuPermissions::pLoginRegister;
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

	static void AddNewUserScreen()
	{
		_DrawScreenHeader("\tAdd New user Screen");

		string UserName = "";

		cout << "\nPlease Enter User Name >> ";
		UserName = clsInputValidate::ReadString();
		while (clsUser::IsUserExist(UserName))
		{
			cout << "\nUser Name is already used, please choose another one >> ";
			UserName = clsInputValidate::ReadString();
		}

		clsUser NewUser = clsUser::GetAddNewUserObject(UserName);

		_ReadUserInfo(NewUser);

		clsUser::enSaveResults SaveResults;

		SaveResults = NewUser.Save();
		switch (SaveResults)
		{
		case clsUser::enSaveResults::svSucceeded:
		{
			cout << "\n[+] User Added Successfully.\n";
			_PrintUser(NewUser);
			break;
		}
		case clsUser::enSaveResults::svFaildUserExists:
		{
			cout << "\n[X] Error User was not saved because User Name in used!\n";
			break;
		}
		case clsUser::enSaveResults::svFaildEmptyObject:
		{
			cout << "\n[X] Error User was not saved because it's Empty.\n";
			break;
		}
		}
	}

};

