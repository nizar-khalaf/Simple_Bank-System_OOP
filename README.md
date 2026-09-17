
# Simple Bank System — C++ OOP

## Project overview

Simple Bank System is a C++ console project. It uses text menus to manage bank clients, money, and system users.

A **client** has a bank account. A **user** signs in and works with client accounts. The project uses classes and local text files.

## Main features

- Add, view, find, update, and delete clients.
- Add money to an account and take money out.
- View account balances and the total balance.
- Send money between two client accounts.
- View a list of money transfers.
- Add, view, find, update, and delete system users.
- Set the actions each user can use.
- Sign in, sign out, and view login records.

## Client management

Each client record has:

- First name and last name.
- Email and phone number.
- Account number and PIN code.
- Account balance.

Use the main menu to show all clients or find one by account number. You can add a new client, change client details, or delete a client.

New clients must have an account number that is not already in use. The update screen can change the name, email, phone, PIN, and balance. It keeps the same account number.

## Transactions

The **Transactions** menu has these options:

| Option | What it does |
| --- | --- |
| Deposit | Adds money to a client account. |
| Withdraw | Takes money out of a client account. |
| Total Balances | Shows each client balance and the total. |
| Transfer | Sends money to another client account. |
| Transfer Log | Shows saved transfer records. |

The deposit, withdraw, and transfer screens ask for an amount above zero. A withdrawal cannot be more than the account balance. The screens ask you to confirm before moving money.

## Money transfers and transfer log

To send money, choose a source account and a destination account. Both accounts must exist. The transfer screen does not allow the same account for both.

The amount cannot be more than the source account balance. After confirmation, the code takes money from the source account, adds it to the destination account, and saves a transfer record.

Each record in `TransferLog.txt` has:

- Date and time.
- Source account number.
- Destination account number.
- Amount sent.
- Both account balances after the transfer.
- Name of the user who made the transfer.

Open **Transactions → Transfer Log** to view these records.

## User management

The **Manage Users** menu lets you list, add, find, update, and delete users. Find a user by username. A new username must not already be in use.

Each user has a first name, last name, email, phone number, username, password, and permissions.

The update and delete screens protect the user named `Admin`. These screens do not let you change or delete that user.

## Permissions

Permissions control which actions a user can use. The program shows **Access Denied** when a user does not have the needed permission.

| Permission | Value |
| --- | ---: |
| Show client list | 1 |
| Add new client | 2 |
| Delete client | 4 |
| Update client information | 8 |
| Find client | 16 |
| Transactions | 32 |
| Manage users | 64 |
| Login register | 128 |
| Full access | -1 |

The code adds the chosen values and saves one number. It uses a bitwise `&` check to test each permission. For example, `17` gives access to the client list and client search. Full access allows all actions.

The Transactions permission covers deposits, withdrawals, balances, transfers, and the transfer log.

The Add User screen can set all listed permissions. The Update User screen has no separate choice for Login Register. Choosing full access still gives access to it.

## Login system and login register

Users sign in with a username and password. The program checks them against `Users.example.txt`.

After three failed attempts, the program ends. This limit applies to the current run. It does not save a permanent account lock.

A successful login adds a record to `Login_Register.txt`. The record has the date, time, username, password in a coded form, and permissions. Failed attempts are not added.

The **Login Register** screen shows saved records, including the decoded password. It needs the Login Register permission or full access.

Choose **Logout** to return to the login screen.

## OOP concepts used

OOP means **Object-Oriented Programming**. It groups data and actions in classes.

| Concept | Example in this project |
| --- | --- |
| Classes and objects | `clsBankClient` holds one client. `clsUser` holds one system user. |
| Encapsulation | Private fields hold data. Getters and setters give access to it. |
| Inheritance | `clsBankClient` and `clsUser` inherit from `clsPerson`. Screen classes inherit from `clsScreen`. |
| Abstraction | Methods such as `Save()` and `Transfer()` keep file and money steps inside a class. |
| Constructors | Constructors set the first values of an object. |
| Function overloading | `Find()` and input helpers have versions with different inputs. |
| Static methods | Shared methods find records, load lists, and show screens. |

## File handling and data storage

The project uses `fstream` to read and write local text files. Each record is on one line. The text `#//#` separates the fields.

| File | Use in the current code |
| --- | --- |
| `Clients.example.txt` | Main client file. Client menus and transactions read and update it. |
| `Users.example.txt` | Main user file. Login and user menus read and update it. |
| `TransferLog.txt` | Stores transfer records. New records go at the end. |
| `Login_Register.txt` | Stores successful login records. New records go at the end. |
| `Clients.txt` | Used by the account-number-and-PIN version of `Find()`. The menus use the other version. |
| `Users.txt` | Present in the repository, but not used by the current user and login code. |

The `.example.txt` files are active data files in this version. Changes made in the program are saved in them.

New clients and users are added to the end of their files. Updates rewrite the file. Deleting a record rewrites the file without that record. There is no database.

User passwords use a simple character shift with key `10`. The code changes each character before saving it and changes it back when reading it. Client PIN codes are saved as plain text. User screens also show decoded passwords.

## Project structure

The source files are in the main project folder. Most code is in header files (`.h`).

| File or group | Purpose |
| --- | --- |
| `Simple_Bank System_OOP.cpp` | Starts the program and repeats the login screen. |
| `Simple_Bank System_OOP.slnx` | Visual Studio solution. |
| `Simple_Bank System_OOP.vcxproj` | C++ project and build settings. |
| `Simple_Bank System_OOP.vcxproj.filters` | File groups for Visual Studio. |
| `clsPerson.h` | Shared name and contact details. |
| `clsBankClient.h` | Client data, file handling, balances, and transfers. |
| `clsUser.h` | User data, permissions, login checks, and login records. |
| `Global.h` | Holds the current signed-in user. |
| `clsScreen.h` | Shared screen title, date, user name, and access check. |
| `clsLoginScreen.h`, `clsMainScreen.h` | Login screen and main menu. |
| `clsClientListScreen.h`, `clsAddNewClientScreen.h`, `clsFindClientScreen.h`, `clsUpdateClientScreen.h`, `clsDeleteClientScreen.h` | Client screens. |
| `clsTransactionScreen.h`, `clsDepositScreen.h`, `clsWithdrawScreen.h`, `clsTotalBalancesScreen.h` | Transaction menu and balance screens. |
| `clsTransferScreen.h`, `clsTransferLogScreen.h` | Money transfer and transfer log screens. |
| `clsManageUsersScreen.h`, `clsUsersListScreen.h`, `clsAddNewUserScreen.h`, `clsFindUserScreen.h`, `clsUpdateUserScreen.h`, `clsDeleteUserScreen.h` | User screens. |
| `clsLoginRegisterScreen.h` | Login record screen. |
| `clsInputValidate.h` | Reads input and checks numbers and ranges. |
| `clsString.h` | Text helpers. |
| `clsDate.h` | Date and time helpers. |
| `clsUtil.h` | Shared helpers, including password coding and numbers as words. |
| `*.txt` | Data and log files listed above. |

## Technologies used

- C++, with C++20 selected in the project settings.
- C++ Standard Library: strings, vectors, file streams, and console input and output.
- Microsoft Visual Studio and MSVC, with platform toolset `v145`.
- Windows SDK, with `10.0` selected in the project file.
- Local text files for storage.

The code uses Microsoft `__declspec(property)` and Windows commands such as `cls` and `pause`. The supplied project is set up for Windows.

## How to build and run

### Requirements

- Windows.
- Visual Studio with **Desktop development with C++** installed.
- MSVC toolset `v145` and a Windows SDK that matches the project settings.
- The project files and active data files in the same project folder.

### Current build note

`clsUtil.h` currently defines `EncryptText(string, short)` twice and `DecryptText(string, short)` twice. The default value in the second pair does not make them different functions. These duplicate definitions must be fixed before the project can build. The steps below describe the build setup; they do not remove this code issue.

### Build in Visual Studio

1. Open `Simple_Bank System_OOP.slnx`. You can also open `Simple_Bank System_OOP.vcxproj` directly.
2. Select **Debug** and **x64**.
3. Open **Project Properties → Configuration Properties → Debugging**. Set **Working Directory** to `$(ProjectDir)`.
4. Choose **Build → Build Solution**.
5. After a successful build, press **Ctrl+F5** to run the program.

The project also has Release and Win32 build settings.

### Build from a terminal

Open a **Developer PowerShell for Visual Studio** window in the project folder. Run:

```powershell
MSBuild "Simple_Bank System_OOP.vcxproj" /p:Configuration=Debug /p:Platform=x64
```

After a successful build, run this command from the same folder:

```powershell
& ".\x64\Debug\Simple_Bank System_OOP.exe"
```

### Use the program

1. Keep `Clients.example.txt` and `Users.example.txt` in the working folder. Do not rename them to `Clients.txt` and `Users.txt`.
2. Sign in with a username and its original password from the active user data. The password text stored in the file is coded.
3. Enter a menu number to choose an action.
4. Use lowercase `y` to confirm an action or `n` to cancel.
5. Choose **Logout** when you finish. Close the console window to leave the program.

The program reads files from its working folder. Starting it from another folder can make client data or login users appear to be missing.
