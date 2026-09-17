#pragma once

#include <iostream>
#include "clsScreen.h"
#include "clsBankClient.h"
#include "clsInputValidate.h"
#include "clsString.h"


using namespace std;


class clsWithdrawScreen : protected clsScreen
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

    static void ShowWithdrawScreen()
    {
        _DrawScreenHeader("\t   Withdraw Screen");

        string AccountNumber = _ReadAccountNumber();

        while (!clsBankClient::IsClientExist(AccountNumber))
        {
            cout << "\n[X] Client with [" << AccountNumber << "] Account Number dose not Exist.\n";
            AccountNumber = _ReadAccountNumber();
        }

        clsBankClient Client = clsBankClient::Find(AccountNumber);
        _PrintClient(Client);

        double Amount = 0;
        cout << "\nPlease Enter Withdraw Amount >> ";
        Amount = clsInputValidate::ReadDblPositiveNumber("\n[X]Invalid Number, please Enter again >> ");

        while (Amount > Client.AccountBalance)
        {
            cout << "\n- The amount you want to withdraw is greater than your current balance.\n";
            cout << "\n- Please enter a Number between 1.- and " << Client.AccountBalance << ".- :";
            Amount = clsInputValidate::ReadDblPositiveNumber("\n[X]Invalid Number, please Enter again >> ");
            
        }
       
        string Answer = "n";
        cout << "\nAre you sure you want to perform this Transaction? y/n >> ";
        cin >> Answer;
        clsString::LowerAllString(Answer);

        if (Answer == "y" || Answer == "yes")
        {
            if (Client.Withdraw(Amount))
            {
                cout << "\nAmount Withdraw Successfully.\n";
                cout << "\nNew Balance is: " << Client.AccountBalance;
            }
            else
            {
                cout << "\nCannot Withdraw, Insuffecient Balance!\n";
                cout << "\nAmount to Withdraw is: " << Amount << ".-";
                cout << "\nYour Balance is: " << Client.AccountBalance << ".-";
            }
        }
        else
        {
            cout << "\nOperation was Cancelled.\n";
        }
    }
};
