#pragma once

#include <iostream>
#include "clsScreen.h"
#include "Global.h"
#include "clsUser.h"
#include "clsMainScreen.h"
#include <conio.h>



using namespace std;


class clsLoginScreen : protected clsScreen
{

private:

	static bool _Login()
	{
		short Trials = 3;
		bool LoginFaild = false;
		string UserName, Password;
		char ch;

		do
		{
			if (LoginFaild)
			{
				Trials--;
				cout << "\n\n[X] Invalid User Name or Password.\n";
				cout << "[-] You have " << Trials << " Trials to login.\n";
			}

			if (Trials == 0)
			{

				cout << "\n\n-- You are Locked after 3 faild Trials --\n\n";
				return false;
			}

			cout << "\n>> Enter User Name: ";
			cin >> UserName;

			cout << "\n>> Enter your Password: ";
			ch = _getch();

			while (ch != 13) // character 13 is enter
			{
				if (ch == 8) // character 8 is backspace
				{
					if (Password.length() > 0)
					{
						cout << "\b \b";	// Erase the last character from the console
						Password.pop_back();	 // Remove the last character from the password

					}
				}
				else
				{
					Password.push_back(ch);
					cout << '*';
				}
				ch = _getch();
			}
			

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

  