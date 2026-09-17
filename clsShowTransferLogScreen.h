#pragma once

#include <iostream>
#include <fstream>
#include "Global.h"
#include "clsBankClient.h"
#include "clsScreen.h"
#include "clsDate.h"


using namespace std;


class clsShowTransferLogScreen : protected clsScreen
{

private:

	static void _PrintTransferLogRegister(clsBankClient sClient, clsBankClient dClient, double Amount, string UserName)
	{
		cout << setw(8) << left << "" << "| " << setw(35) << left << LoginRegisterRecord.DateTime;
		cout << "| " << setw(20) << left << LoginRegisterRecord.UserName;
		cout << "| " << setw(20) << left << LoginRegisterRecord.Password;
		cout << "| " << setw(10) << left << LoginRegisterRecord.Permissions;

		cout << "| " << setw(37) << left << sC
	}
};

