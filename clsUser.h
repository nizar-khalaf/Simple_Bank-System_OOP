#pragma once

#include <iostream>
#include <string>
#include "clsPerson.h"
#include "clsString.h"
#include <vector>
#include <fstream>
#include "clsDate.h"
#include "clsUtil.h"


using namespace std;


class clsUser : public clsPerson
{

private:

	
	enum enMode { EmptyMode = 0, UpdateMode = 1, AddNewMode = 2 };

	enMode _Mode;
	string _UserName;
	string _Password;
	int _Permissions;

	bool _MarkedForDelete = false;

	static clsUser _ConvertLineToUserObject(string DataLine)
	{
		vector <string> vUserData;
		vUserData= clsString::Split(DataLine, "#//#");

		return clsUser(enMode::UpdateMode,
			vUserData[0],
			vUserData[1],
			vUserData[2],
			vUserData[3],
			vUserData[4],
			clsUtil::DecryptText(vUserData[5], 10),
			stoi(vUserData[6]));
			
	}
	
	static vector <clsUser> _LoadUsersDataFromFile()
	{
		vector <clsUser> _vUsers;

		fstream MyFile;

		MyFile.open("Users.example.txt", ios::in);		// read mode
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

				clsUser User = _ConvertLineToUserObject(Line);
				_vUsers.push_back(User);
				
			}
			MyFile.close();
		}

		return _vUsers;
	}
	
	static string _ConverUserObjectToLine(clsUser User, string Seperator = "#//#")
	{
		string _UserData = "";
		_UserData += User.FirstName + Seperator;
		_UserData += User.LastName + Seperator;
		_UserData += User.Email + Seperator;
		_UserData += User.Phone + Seperator;
		_UserData += User._UserName + Seperator;
		_UserData += clsUtil::EncryptText(User._Password, 10) + Seperator;
		_UserData += to_string(User._Permissions);

		return _UserData;
	}
	
	void _AddNew()
	{
		_AddDataLineToFile(_ConverUserObjectToLine(*this));
	}

	static clsUser _GetEmptyUserObject()
	{
		return clsUser(enMode::EmptyMode, "", "", "", "", "", "", 0);
	}

	static void _SaveUsersDataToFile(vector <clsUser> _vUsers)
	{
		fstream MyFile;
		MyFile.open("Users.example.txt", ios::out);		//write mode

		if (MyFile.is_open())
		{
			string DataLine = "";

			for (clsUser& User : _vUsers)
			{
				if (User._MarkedForDelete != true)
				{
					//we only write records that are not marked for delete.
					DataLine = _ConverUserObjectToLine(User);
					MyFile << DataLine << endl;
				}
			}
			MyFile.close();
		}
	}

	void _Update()
	{
		vector <clsUser> _vUsers;
		_vUsers = _LoadUsersDataFromFile();

		for (clsUser& User : _vUsers)
		{
			if (User.UserName == UserName)
			{
				User = *this;
				break;
			}
		}
		_SaveUsersDataToFile(_vUsers);
	}

	void _AddDataLineToFile(string DataLine)
	{
		fstream MyFile;
		MyFile.open("Users.example.txt", ios::out | ios::app);

		if (MyFile.is_open())
		{
			MyFile << DataLine << endl;
			MyFile.close();
		}

	}

	struct stLoginRegisterRecord;
	static stLoginRegisterRecord _ConvertLoginRegisterLineToRecord(string Line, string Seperator = "#//#")
	{
		stLoginRegisterRecord stLoginRegisterDataLine;

		vector <string> DataLine = clsString::Split(Line, Seperator);
		stLoginRegisterDataLine.DateTime = DataLine[0];
		stLoginRegisterDataLine.UserName = DataLine[1];
		stLoginRegisterDataLine.Password = clsUtil::DecryptText(DataLine[2], 10);
		stLoginRegisterDataLine.Permissions = stoi(DataLine[3]);
		return stLoginRegisterDataLine;
	}

	string _ConverLoginRegisterRecordToLine(string Seperator = "#//#")
	{
		string _LoginRecord = "";

		_LoginRecord += clsDate::GetSystemDateTimeString() + Seperator;
		_LoginRecord += UserName + Seperator;
		_LoginRecord += clsUtil::EncryptText(Password, 10) + Seperator;
		_LoginRecord += to_string(Permissions);

		return _LoginRecord;
	}

public:

	struct stLoginRegisterRecord
	{
		string DateTime;
		string UserName;
		string Password;
		int Permissions;

	};

	enum enMainMenuPermissions {
		pShowClientList = 1,
		pAddNewClient = 2,
		pDeleteClient = 4,
		pUpdateClientInfo = 8,
		pFindClient = 16,
		pTransactions = 32,
		pManageUsers = 64,
		pLoginRegister = 128,
		pCurrencyExchange = 256,
		pFullAccess = -1
	};

	bool IsEmpty()
	{
		return (_Mode == enMode::EmptyMode);
	}

	bool MarkedForDelete()
	{
		return _MarkedForDelete;
	}

	clsUser(enMode Mode, string FirstName, string LastName, string Email, string Phone, string UserName, string Password, int Permissions)
		: clsPerson(FirstName, LastName, Email, Phone)
	{
		_Mode = Mode;
		_UserName = UserName;
		_Password = Password;
		_Permissions = Permissions;

	}

	void SetUserName(string UserName)
	{
		_UserName = UserName;
	}

	string GetUserName()
	{
		return _UserName;
	}
	__declspec(property(get = GetUserName, put = SetUserName)) string UserName;

	void SetPassword(string Password)
	{
		_Password = Password;
	}

	string GetPassword()
	{
		return _Password;
	}
	__declspec(property(get = GetPassword, put = SetPassword)) string Password;

	void SetPermissions(int Permissions)
	{
		_Permissions = Permissions;
	}

	int GetPermissions()
	{
		return _Permissions;
	}
	__declspec(property(get = GetPermissions, put = SetPermissions)) int Permissions;

	static clsUser Find(string UserName)
	{
		fstream MyFile;
		MyFile.open("Users.example.txt", ios::in);		//reda mode;

		string Line = "";

		if (MyFile.is_open())
		{
			while (getline(MyFile, Line))
			{
				if (Line.empty())
				{
					continue;
				}

				clsUser User = _ConvertLineToUserObject(Line);
				if (User.UserName == UserName)
				{
					MyFile.close();
					return User;
					
				}
			}

			MyFile.close();
		}
		return _GetEmptyUserObject();
	}

	static clsUser Find(string UserName, string Password)
	{
		fstream MyFile;
		MyFile.open("Users.example.txt", ios::in);		//reda mode;

		string Line = "";

		if (MyFile.is_open())
		{

			while (getline(MyFile, Line))
			{
				if (Line.empty())
				{
					continue;
				}

				clsUser User = _ConvertLineToUserObject(Line);
				if (User.UserName == UserName && User.Password == Password)
				{
					MyFile.close();
					return User;

				}
			}

			MyFile.close();
		}
		return _GetEmptyUserObject();
	}

	static bool IsUserExist(string UserName)
	{
		clsUser User = clsUser::Find(UserName);
		return (!User.IsEmpty());
	}

	enum enSaveResults { svFaildEmptyObject = 0, svSucceeded = 1, svFaildUserExists = 2 };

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
			
			//This will add new record to file or database
			if (clsUser::IsUserExist(_UserName))
			{
				return enSaveResults::svFaildUserExists;
			}
			else
			{
				_AddNew();

				//We need to set the mode to update after add new
				_Mode = enMode::UpdateMode;
				return enSaveResults::svSucceeded;
			}
		}
		}
	}

	bool Delete()
	{
		vector <clsUser> _vUsers;
		_vUsers = _LoadUsersDataFromFile();

		for (clsUser& U : _vUsers)
		{
			if (U.UserName == _UserName)
			{
				U._MarkedForDelete = true;
				break;
			}

		}

		_SaveUsersDataToFile(_vUsers);

		*this = _GetEmptyUserObject();

		return true;

	}

	static clsUser GetAddNewUserObject(string UserName)
	{
		return clsUser(enMode::AddNewMode, "", "", "", "", UserName, "", 0);
	}

	static vector <clsUser> GetUsersList()
	{
		return _LoadUsersDataFromFile();
	}

	bool CheckAccessPermission(enMainMenuPermissions Permission)
	{
		if (this->Permissions == enMainMenuPermissions::pFullAccess)
		{
			return true;
		}

		if ((Permission & this->Permissions) == Permission)
		{
			return true;
		}
		else
		{
			return false;
		}
	}

	void RegisterLogIn()
	{
		string DataLine = _ConverLoginRegisterRecordToLine();
		fstream MyFile;
		MyFile.open("Login_Register.txt", ios::out | ios::app);

		if (MyFile.is_open())
		{
			MyFile << DataLine << endl;
			MyFile.close();
		}

	}

	static vector <stLoginRegisterRecord> LoadLoginRegisterDataFromFile()
	{
		vector <stLoginRegisterRecord> vLoginRegisterData;
		fstream MyFile;
		MyFile.open("Login_Register.txt", ios::in);		//read mode

		if (MyFile.is_open())
		{
			string Line = "";
			while (getline(MyFile, Line))
			{
				if (Line.empty())
				{
					continue;
				}

				stLoginRegisterRecord stLoginRegisterData = _ConvertLoginRegisterLineToRecord(Line);
				vLoginRegisterData.push_back(stLoginRegisterData);
			}

			MyFile.close();
		}

		return vLoginRegisterData;
	}
};

