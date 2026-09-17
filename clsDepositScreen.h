#pragma once

#include <iostream>
#include "clsScreen.h"
#include "clsBankClient.h"
#include "clsInputValidate.h"
#include "clsString.h"

using namespace std;


class clsDepositScreen : protected clsScreen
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

    static string _ReadAccountNumber()
    {
        string AccountNumber;

        cout << "\nPlease Enter Account Number >> ";
        AccountNumber = clsInputValidate::ReadString();
        return AccountNumber;

    }

public:

    static void ShowDepositScreen()
    {
        _DrawScreenHeader("\t   Deposit Screen");

        string AccountNumber = _ReadAccountNumber();

        while (!clsBankClient::IsClientExist(AccountNumber))
        {
            cout << "\n[X] Client with [" << AccountNumber << "] Account Number dose not Exist.\n";
            AccountNumber = _ReadAccountNumber();
        }

        clsBankClient Client = clsBankClient::Find(AccountNumber);
        _PrintClient(Client);

        double Amount = 0;
        cout << "\nPlease Enter Deposit Amount >> ";
        Amount = clsInputValidate::ReadDblPositiveNumber("\n[X]Invalid Number, please Enter again >> ");

        string Answer = "n";
        cout << "\nAre you sure you want to perform this Transaction? y/n >> ";
        cin >> Answer;
        clsString::LowerAllString(Answer);

        if (Answer == "y" || Answer == "yes")
        {
            Client.Deposit(Amount);
            cout << "\nAmount Deposited Successfully.\n";
            cout << "\nNew Balanace Is: " << Client.AccountBalance << ".-";
        }
        else
        {
            cout << "\nOperation was Cancelled.\n";
        }
    }
};

