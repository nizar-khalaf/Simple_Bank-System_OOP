#pragma once

#include <iostream>
#include "clsScreen.h"
#include "Global.h"
#include "clsUser.h"
#include "clsMainScreen.h"



using namespace std;


class clsLoginScreen : protected clsScreen
{

private:

	static bool _Login()
	{
		short Trials = 3;
		bool LoginFaild = false;
		string UserName, Password;

		do
		{
			if (LoginFaild)
			{
				Trials--;
				cout << "\n[X] Invalid User Name or Password.\n";
				cout << "[-] You have " << Trials << " Trials to login.\n";
			}

			if (Trials == 0)
			{

				cout << "\n\n-- You are Locked after 3 faild Trials --\n\n";
				return false;
			}

			cout << "\n>> Enter User Name: ";
			cin >> UserName;

			cout << ">> Enter the Password: ";
			cin >> Password;

			CurrentUser = clsUser::Find(UserName, Password);
			LoginFaild = CurrentUser.IsEmpty();

		} while (LoginFaild);

		CurrentUser.RegisterLogIn();
		clsMainScreen::ShowMainMenue();
		return true;
		
	}

public:

	static bool ShowLoginScreen()
	{
		system("cls");
		_DrawScreenHeader("\t  Login Screen");
		return _Login();
		
	}

};

  