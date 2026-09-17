#pragma once
#include <iostream>
#include "Global.h"
#include "clsUser.h"
#include "clsDate.h"



using namespace std;

class clsScreen
{

protected:

    static void _DrawScreenHeader(string Title, string SubTitle = "")
    {
        cout << "\t\t\t\t\t_____________________________________";
        cout << "\n\n\t\t\t\t\t  " << Title;
        if (SubTitle != "")
        {
            cout << "\n\t\t\t\t\t  " << SubTitle;
        }
        cout << "\n\t\t\t\t\t_____________________________________\n\n";
        cout << "\t\t\t\t\tUser: " << CurrentUser.UserName << endl;
        cout << "\t\t\t\t\tDate: " << clsDate::DateToString(clsDate()) << endl << endl;
    }

    static bool CheckAccessRigths(clsUser::enMainMenuPermissions Permission)
    {
        if (!CurrentUser.CheckAccessPermission(Permission))
        {
            system("cls");
            cout << "\n\n\n\t\t\t\t-----------------------------------------------------------------\n";
            cout << "\t\t\t\t\tAccess Denied!\n\t\t\t\t\tYou don't have Permission to perform this Operation.\n";
            cout << "\t\t\t\t\tPlease contact your Admin\n";
            cout << "\t\t\t\t-----------------------------------------------------------------\n\n";
            return false;
        }
        else
        {
            return true;
        }
    }


};

