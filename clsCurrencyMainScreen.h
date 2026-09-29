#pragma once


#include <iostream>
#include <iomanip>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsCurrenciesListScreen.h"
#include "clsFindCurrencyScreen.h"
#include "clsUpdateCurrencyScreen.h"
#include "clsCurrencyCalculatorScreen.h"


using namespace std;


class clsCurrencyMainScreen : protected clsScreen
{
private:

    enum enCurrencyMenueOptions { eListCurrency = 1, eFindCurrency = 2, eUpdateRate = 3, eCurrencyCalculator = 4, eMainMenue = 5 };

    static short _ReadCurrencyExchangeMenueOption()
    {
        cout << "\nChoose what do you want to do? [1 to 5] >> ";
        short Choice = clsInputValidate::ReadShortNumberBetween(1, 5, "\nPlease Enter a Number between 1 to 5 >> ");
        return Choice;
    }

    static void _GoBackToCurrencyExchangeScreen()
    {
        cout << "\n\nPress any key to go back to Manage Users Menue...";
        system("pause>0");
        ShowCurrencyExchangeScreen();
        
    }

    static void _ShowCurrencyListScreen()
    {
        //cout << "\nCurrency List Screen will be here...\n";
        clsCurrenciesListScreen::ShowCurrenciesListScreen();
    }

    static void _ShowFindCurrencyScreen()
    {
       // cout << "\nFind Currency Screen will be here...\n";
        clsFindCurrencyScreen::ShowFindCurrencyScreen();
    }

    static void _ShowUpdateRateScreen()
    {
       // cout << "\nUpdate Rate Screen will be here...\n";
        clsUpdateCurrencyScreen::ShowUpdateCurrencyScreen();
    }

    static void _ShowCurrencyCalculatorScreen()
    {
       // cout << "\nCurrency Calculator Screen will be here...\n";
        clsCurrencyCalculatorScreen::ShowCurrencyCalculatorScreen();
    }

    static void _PerformCurrencyMenueOptions(enCurrencyMenueOptions CurrencyMenueOptions)
    {
        switch (CurrencyMenueOptions)
        {
        case enCurrencyMenueOptions::eListCurrency:
        {
            system("cls");
            _ShowCurrencyListScreen();
            _GoBackToCurrencyExchangeScreen();
            break;
        }
        case enCurrencyMenueOptions::eFindCurrency:
        {
            system("cls");
            _ShowFindCurrencyScreen();
            _GoBackToCurrencyExchangeScreen();
            break;
        }
        case enCurrencyMenueOptions::eUpdateRate:
        {
            system("cls");
            _ShowUpdateRateScreen();
            _GoBackToCurrencyExchangeScreen();
            break;
        }
        case enCurrencyMenueOptions::eCurrencyCalculator:
        {
            system("cls");
            _ShowCurrencyCalculatorScreen();
            _GoBackToCurrencyExchangeScreen();
            break;
        }
        case enCurrencyMenueOptions::eMainMenue:
        {
            return;
        }
        }
    }

public:

    static void ShowCurrencyExchangeScreen()
    {

        if (!CheckAccessRigths(clsUser::enMainMenuPermissions::pCurrencyExchange))
        {
            return;     // this will exit the function and it will not continue
        }

        system("cls");
        _DrawScreenHeader("  Currency Exchange Main Screen");

        cout << setw(37) << left << "" << "===========================================\n";
        cout << setw(37) << left << "" << "\t\t  Currency Exchange Menue\n";
        cout << setw(37) << left << "" << "===========================================\n";
        cout << setw(37) << left << "" << "\t[1] List Currency.\n";
        cout << setw(37) << left << "" << "\t[2] Find Currency.\n";
        cout << setw(37) << left << "" << "\t[3] Update Rate.\n";
        cout << setw(37) << left << "" << "\t[4] Currency Calculator.\n";
        cout << setw(37) << left << "" << "\t[5] Main Menue.\n";
        cout << setw(37) << left << "" << "===========================================\n";

        _PerformCurrencyMenueOptions((enCurrencyMenueOptions)_ReadCurrencyExchangeMenueOption());
    }

};

