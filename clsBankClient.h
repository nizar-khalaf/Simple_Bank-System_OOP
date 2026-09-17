#pragma once

#include <iostream>
#include <string>
#include "clsPerson.h"
#include "clsString.h"
#include <fstream>
#include <vector>

using namespace std;

class clsBankClient :public clsPerson
{

private:

    enum enMode { EmptyMode = 0, UpdateMode = 1, AddNewMode = 2 };
    enMode _Mode;
    string _AccountNumber;
    string _PinCode;
    float _AccountBalance;
    bool _MarkedForDelete = false;

    static clsBankClient _ConvertLineToClientObject(string Line, string Seperator = "#//#")
    {
        vector<string> vClientData;
        vClientData = clsString::Split(Line, Seperator);

        return clsBankClient(enMode::UpdateMode,
                             vClientData[0],
                             vClientData[1],
                             vClientData[2],
                             vClientData[3], 
                             vClientData[4],
                             vClientData[5], 
                             stod(vClientData[6]));

    }

    static vector <clsBankClient> _LoadClientsDataFromFile()
    {
        vector <clsBankClient> vClients;

        fstream MyFile;
        MyFile.open("Clients.example.txt", ios::in);     //raed mode

        if (MyFile.is_open())
        {
            string Line;

            while (getline(MyFile, Line))
            {
                //Skip empty lines in the file
                if (Line.empty())
                    continue;

                clsBankClient Client = _ConvertLineToClientObject(Line);

                vClients.push_back(Client);
            }

            MyFile.close();
        }

        return vClients;
    }

    static string _ConvertClientObjectToLine(clsBankClient ClientsData, string Seperator = "#//#")
    {
        string _ClientRecord = "";

        _ClientRecord += ClientsData.FirstName + Seperator;
        _ClientRecord += ClientsData.LastName + Seperator;
        _ClientRecord += ClientsData.Email + Seperator;
        _ClientRecord += ClientsData.Phone + Seperator;
        _ClientRecord += ClientsData.AccountNumber() + Seperator;
        _ClientRecord += ClientsData.PinCode + Seperator;
        _ClientRecord += to_string(ClientsData.AccountBalance);

        return _ClientRecord;
    }

    static void _SaveClientsDataToFile(vector <clsBankClient> _vClients)
    {
        fstream MyFile;
        MyFile.open("Clients.example.txt", ios::out);       //overwrite

        string DataLine = "";

        if (MyFile.is_open())
        {
            for (clsBankClient C : _vClients)
            {
                if (C._MarkedForDelete == false)
                {
                    //we only write records that are not marked for delete.
                    DataLine = _ConvertClientObjectToLine(C);
                    MyFile << DataLine << endl;

                }
                
            }

            MyFile.close();
        }

    }

    void _Update()
    {
        vector <clsBankClient> _vClients;
        _vClients = _LoadClientsDataFromFile();

        for (clsBankClient& C : _vClients)
        {
            if (C.AccountNumber() == AccountNumber())
            {
                C = *this;
                break;
            }
        }
        _SaveClientsDataToFile(_vClients);

    }

    void _AddDataLineToFile(string stDataLine)
    {
        fstream MyFile;
        MyFile.open("Clients.example.txt", ios::out | ios::app);

        if (MyFile.is_open())
        {

            MyFile << stDataLine << endl;

            MyFile.close();
        }

    }

    void _AddNew()
    {
        _AddDataLineToFile(_ConvertClientObjectToLine(*this));
    }

    string _PrepareTransferLogRecord(double Amount, clsBankClient DestinationClient, string UserName, string Seperator = "#//#")
    {
        string TransferLogRecord = "";
        TransferLogRecord += clsDate::GetSystemDateTimeString() + Seperator;
        TransferLogRecord += AccountNumber() + Seperator;
        TransferLogRecord += DestinationClient.AccountNumber() + Seperator;
        TransferLogRecord += to_string(Amount) + Seperator;
        TransferLogRecord += to_string(AccountBalance) + Seperator;
        TransferLogRecord += to_string(DestinationClient.AccountBalance) + Seperator;
        TransferLogRecord += UserName;
        return TransferLogRecord;
    }

    void _RegisterTransferLog(double Amount, clsBankClient DestinationClient, string UserName)
    {
        string DataLine = _PrepareTransferLogRecord(Amount, DestinationClient, UserName);

        fstream MyFile;
        MyFile.open("TransferLog.txt", ios::out | ios::app);

        if (MyFile.is_open())
        {
            MyFile << DataLine << endl;
            MyFile.close();
        }
    }

    struct stTransferLogRecord;
    static stTransferLogRecord _ConvertTransferLogLineToRecord(string Line, string Seperator = "#//#")
    {
        stTransferLogRecord TransferLogRecord;

        vector <string> vTransferLogLine = clsString::Split(Line, Seperator);
        TransferLogRecord.DateTime = vTransferLogLine[0];
        TransferLogRecord.SourceAccountNumber = vTransferLogLine[1];
        TransferLogRecord.DestinationAccountNumber = vTransferLogLine[2];
        TransferLogRecord.Amount = stod(vTransferLogLine[3]);
        TransferLogRecord.srcBalanceAfter = stod(vTransferLogLine[4]);
        TransferLogRecord.destBalanceAfter = stod(vTransferLogLine[5]);
        TransferLogRecord.UserName = vTransferLogLine[6];

        return TransferLogRecord;
        
    }

    static clsBankClient _GetEmptyClientObject()
    {
        return clsBankClient(enMode::EmptyMode, "", "", "", "", "", "", 0);
    }

public:

    struct stTransferLogRecord
    {
        string DateTime;
        string SourceAccountNumber;
        string DestinationAccountNumber;
        double Amount;
        double srcBalanceAfter;
        double destBalanceAfter;
        string UserName;
    };

    clsBankClient(enMode Mode, string FirstName, string LastName,
                  string Email, string Phone, string AccountNumber, string PinCode,
                  float AccountBalance) : 
        clsPerson(FirstName, LastName, Email, Phone)

    {
        _Mode = Mode;
        _AccountNumber = AccountNumber;
        _PinCode = PinCode;
        _AccountBalance = AccountBalance;

    }

    bool IsEmpty()
    {
        return (_Mode == enMode::EmptyMode);
    }

    string AccountNumber()
    {
        return _AccountNumber;
    }

    void SetPinCode(string PinCode)
    {
        _PinCode = PinCode;
    }

    string GetPinCode()
    {
        return _PinCode;
    }
    __declspec(property(get = GetPinCode, put = SetPinCode)) string PinCode;

    void SetAccountBalance(float AccountBalance)
    {
        _AccountBalance = AccountBalance;
    }

    float GetAccountBalance()
    {
        return _AccountBalance;
    }
    __declspec(property(get = GetAccountBalance, put = SetAccountBalance)) float AccountBalance;

    static clsBankClient Find(string AccountNumber)
    {

        fstream MyFile;
        MyFile.open("Clients.example.txt", ios::in);    //read Mode

        if (MyFile.is_open())
        {
            string Line;
            while (getline(MyFile, Line))
            {
                                        
                //Skip empty lines in the file
                if (Line.empty())
                {
                    continue;
                } 

                clsBankClient Client = _ConvertLineToClientObject(Line);
                if (Client.AccountNumber() == AccountNumber)
                {
                    MyFile.close();
                    return Client;
                }

            }

            MyFile.close();

        }

        return _GetEmptyClientObject();
    }

    static clsBankClient Find(string AccountNumber, string PinCode)
    {

        fstream MyFile;
        MyFile.open("Clients.txt", ios::in);//read Mode

        if (MyFile.is_open())
        {
            string Line;
            while (getline(MyFile, Line))
            {

                //Skip empty lines in the file
                if (Line.empty())
                    continue;

                clsBankClient Client = _ConvertLineToClientObject(Line);
                if (Client.AccountNumber() == AccountNumber && Client.PinCode == PinCode)
                {
                    MyFile.close();
                    return Client;
                }

            }

            MyFile.close();

        }
        return _GetEmptyClientObject();
    }

    static bool IsClientExist(string AccountNumber)
    {

        clsBankClient Client1 = clsBankClient::Find(AccountNumber);

        return (!Client1.IsEmpty());
    }

    enum enSaveResults { svFaildEmptyObject = 0, svSucceeded = 1, svFaildAccountNumberExists = 2 };

    enSaveResults Save()
    {
        switch (_Mode)
        {
        case enMode::EmptyMode:
        {
            return enSaveResults::svFaildEmptyObject;
        }

        case enMode::UpdateMode:
        {
            _Update();

            return enSaveResults::svSucceeded;
            
        }
        case enMode::AddNewMode:
        {
            //this will add new record to File or Database.
            if (clsBankClient::IsClientExist(_AccountNumber))
            {
                return enSaveResults::svFaildAccountNumberExists;
            }
            else
            {
                _AddNew();

                //We need to set the Mode to Update after add new record.
                _Mode = enMode::UpdateMode;
                return enSaveResults::svSucceeded;
            }
        }

        }
    }

    static clsBankClient GetAddNewClientObject(string AccounNumber)
    {
        return clsBankClient(enMode::AddNewMode, "", "", "", "", AccounNumber, "", 0);
    }

    bool Delete() 
    {
        vector <clsBankClient> _vClients;
        _vClients = _LoadClientsDataFromFile();

        for (clsBankClient& C : _vClients)
        {
            if (C.AccountNumber() == _AccountNumber)
            {
                C._MarkedForDelete = true;
                break;
            }
        }

        _SaveClientsDataToFile(_vClients);

        *this = _GetEmptyClientObject();

        return true;
    }

    static vector <clsBankClient> GetClientsList()
    {
        return _LoadClientsDataFromFile();
    }

    static double GetTotalBalances()
    {
        vector <clsBankClient> vClients = clsBankClient::GetClientsList();

        double TotalBalances = 0;

        for (clsBankClient Client : vClients)
        {
            TotalBalances += Client.AccountBalance;
        }

        return TotalBalances;
    }

    void Deposit(double Amount)
    {
        _AccountBalance += Amount;
        Save();
    }

    bool Withdraw(double Amount)
    {
        if (Amount > _AccountBalance)
        {
            return false;
        }
        else
        {
            _AccountBalance -= Amount;
            Save();
        }
    }

    bool Transfer(double Amount, clsBankClient& DestinationClient, string UserName)
    {
        if (Amount > AccountBalance)
        {
            return false;
        }

        Withdraw(Amount);
        DestinationClient.Deposit(Amount);
        _RegisterTransferLog(Amount, DestinationClient, UserName);
        return true;
    }

    static vector <stTransferLogRecord> GetTransferLogList()
    {
        vector <stTransferLogRecord> vTransferLogRecord;

        fstream MyFile;
        MyFile.open("TransferLog.txt", ios::in);        //read mode

        if (MyFile.is_open())
        {
            string DataLine;
            stTransferLogRecord TransferLogRecord;

            while (getline(MyFile, DataLine))
            {
                if (DataLine.empty())
                {
                    continue;
                }

                TransferLogRecord = _ConvertTransferLogLineToRecord(DataLine);
                vTransferLogRecord.push_back(TransferLogRecord);
            }

            MyFile.close();
        }

        return vTransferLogRecord;
    }
};
