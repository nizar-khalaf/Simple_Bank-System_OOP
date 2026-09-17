#pragma once

#include <iostream>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsUser.h"
#include "clsManageUsersScreen.h"
#include "String"


using namespace std;


class clsDeleteUserScreen : protected clsScreen
{

private:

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

	

	static void ShowDeleteUserScreen()
	{

		_DrawScreenHeader("\tDelete User Screen");

		string UserName = "";
		string Answer = "no";

		cout << "\nEnter User Name >> ";
		UserName = clsInputValidate::ReadString();

		while (!clsUser::IsUserExist(UserName))
		{
			cout << "\n[X] User not found, choose another one >> ";
			UserName = clsInputValidate::ReadString();
		}

		clsUser User = clsUser::Find(UserName);

		if (User.UserName == "Admin")
		{
			cout << "\n[X] You cannot Delete The Admin.\n";
			return;
		}
		else
		{
			_PrintUser(User);
		}

		cout << "\nAre you sure, you want Delete this User? y/n >> ";
		Answer = clsInputValidate::ReadString();

		Answer = clsString::LowerAllString(Answer);

		if (Answer == "y" || Answer == "yes")
		{
			if (User.Delete())
			{
				cout << "\nClient Deleted Seccessfully.\n";
				_PrintUser(User);
			}
			else
			{
				cout << "\nError Client Was not Deleted\n.";
			}
		}

	}
};

