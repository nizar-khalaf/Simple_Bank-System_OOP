#pragma once

#include <iostream>
#include "clsScreen.h"
#include "clsBankClient.h"
#include "clsInputValidate.h"
#include "clsString.h"
#include "Global.h"

using namespace std;


class clsTransferScreen : protected clsScreen
{

private:

    static void _PrintClient(clsBankClient Client)
    {
        cout << "\nClient Card:";
        cout << "\n______________________________________";
        cout << "\nFull Name   : " << Client.FullName();
        cout << "\nAcc. Number : " << Client.AccountNumber();
        cout << "\nBalance     : " << Client.AccountBalance;
        cout << "\n______________________________________\n";

    }	

    static string _ReadAccountNumber(string Message)
    {
        string AccountNumber;

        cout << Message;
        AccountNumber = clsInputValidate::ReadString();

        while (!clsBankClient::IsClientExist(AccountNumber))
        {
            cout << "\n[X] Client with [" << AccountNumber << "] Account Number dose not Exist >> ";
            AccountNumber = clsInputValidate::ReadString();
        }

        return AccountNumber;
    }

   static double _ReadAmount(clsBankClient SourceClient)
    {
        double Amount = 0;
        cout << "\nPlease Enter Transfer Amount >> ";
        Amount = clsInputValidate::ReadDblPositiveNumber("\n[X]Invalid Number, please Enter again >> ");

        while (Amount > SourceClient.AccountBalance)
        {
            cout << "\n- The amount you want to Transfer is greater than your current Balance.\n";
            cout << "\n- Please enter a Number between 1.- and " << SourceClient.AccountBalance << ".- >>";
            Amount = clsInputValidate::ReadDblPositiveNumber("\n[X]Invalid Number, please Enter again >> ");

        }

        return Amount;
    }

   static bool _IsSameAccount(clsBankClient SourceClient, clsBankClient DestinationClient)
   {
       return (SourceClient.AccountNumber() == DestinationClient.AccountNumber());
   }



public:

    static void ShowTransferScreen()
    {

        _DrawScreenHeader("\t   TransferScrren");

       
        //    Transfer From.
        clsBankClient SourceClient = clsBankClient::Find(_ReadAccountNumber("\nPlease Enter Account Number to Transfer From >> "));
        _PrintClient(SourceClient);


        //    Transfer To.
        clsBankClient DestinationClient = clsBankClient::Find(_ReadAccountNumber("\nPlease Enter Account Number to Transfer To >> "));
      
        while (_IsSameAccount(SourceClient, DestinationClient))
        {
            cout << "\n[X] Invalid You cannot Transfer Money to the Same Account!\n";
            DestinationClient = clsBankClient::Find(_ReadAccountNumber("\nPlease Enter Account Number to Transfer To >> "));

        }

        _PrintClient(DestinationClient);
       
        
        double Amount = _ReadAmount(SourceClient);

        string Answer = "yes";
        cout << "\nAre you sure you want to perform this Transaction? y/n >> ";
        cin >> Answer;
        clsString::LowerAllString(Answer);

        if (Answer == "y" || Answer == "yes")
        {        
            if (SourceClient.Transfer(Amount, DestinationClient, CurrentUser.GetUserName()))
            {
                cout << "\nTransfer done Successfully.\n";
            }
            else
            {
                cout << "\nOperation was Cancelled.\n";
            }
        }
        

        _PrintClient(SourceClient);
        _PrintClient(DestinationClient);

        
    }
};

