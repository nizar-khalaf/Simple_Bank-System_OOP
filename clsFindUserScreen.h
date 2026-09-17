#pragma once

#include <iostream>
#include "clsScreen.h"
#include "clsString.h"
#include "clsUser.h"
#include "clsInputValidate.h"


using namespace std;


class clsFindUserScreen : protected clsScreen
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

	

	static void ShwoFindUserScreen()
	{
		_DrawScreenHeader("\tFind User Screen");

		string UserName = "";

		cout << "\nPlease Enter User Name >> ";
		UserName = clsInputValidate::ReadString();

		while (!clsUser::IsUserExist(UserName))
		{
			cout << "\nUser not found, choose another one >> ";
			UserName = clsInputValidate::ReadString();
		}

		clsUser User = clsUser::Find(UserName);

		if (!User.IsEmpty())
		{
			cout << "\n[+] User Found:";
			_PrintUser(User);

		}
		else
		{
			cout << "\nUser was not Found.\n";
		}
			
	}


};

