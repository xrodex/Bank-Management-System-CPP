#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsCurrenciesListScreen.h"
#include "clsFindCurrencyScreen.h"
#include "clsUpdateCurrencyRateScreen.h"
#include "clsCurrencyCalculatorScreen.h"

using namespace std;

class clsCurrencyExchangeMainScreen :protected clsScreen
{

private:

    enum enCurrenciesOptions
    {
        eListCurrencies = 1,
        eFindCurrency = 2,
        eUpdateCurrencyRate = 3,
        eCurrencyCalc = 4,
        eMainMenu = 5
    };

    static short _ReadMainMenueOption()
    {
        cout << "\n\t\t\t  Select an option [1-5] : ";

        short Choice =
            clsInputValidate::ReadNumberBetween<short>(1, 5, "\t\t\t  [ ERROR ]   Enter a number from 1 to 5 : ");
        return Choice;
    }

    static  void _GoBackToCurrenciesenue()
    {
        cout << "\n\n\t\t\t+--------------------------------------------------------------+\n";
        cout << "\t\t\t  Press any key to return to the Currency Menu...";

        system("pause>0");
        ShowCurrenciesMenue();
    }

    static void _ShowCurrenciesListScreen()
    {
        clsCurrenciesListScreen::ShowCurrenciesListScreen();
    }

    static void _ShowFindCurrencyScreen()
    {
        clsFindCurrencyScreen::ShowFindCurrencyScreen();
    }

    static void _ShowUpdateCurrencyRateScreen()
    {
        clsUpdateCurrencyRateScreen::ShowUpdateCurrencyRateScreen();
    }

    static void _ShowCurrencyCalculatorScreen()
    {
        clsCurrencyCalculatorScreen::ShowCurrencyCalculatorScreen();
    }

    static void _PerfromMainMenueOption(enCurrenciesOptions MainMenueOption)
    {
        switch (MainMenueOption)
        {
        case enCurrenciesOptions::eListCurrencies:
        {
            system("cls");
            _ShowCurrenciesListScreen();
            _GoBackToCurrenciesenue();
            break;
        }

        case enCurrenciesOptions::eFindCurrency:
            system("cls");
            _ShowFindCurrencyScreen();
            _GoBackToCurrenciesenue();
            break;

        case enCurrenciesOptions::eUpdateCurrencyRate:
            system("cls");
            _ShowUpdateCurrencyRateScreen();
            _GoBackToCurrenciesenue();
            break;

        case enCurrenciesOptions::eCurrencyCalc:
            system("cls");
            _ShowCurrencyCalculatorScreen();
            _GoBackToCurrenciesenue();
            break;

        case enCurrenciesOptions::eMainMenu:
        {

        }
        }
    }

public:

    static void ShowCurrenciesMenue()
    {
        system("cls");
        _DrawScreenHeader("CURRENCY EXCHANGE");

        cout << "\t\t\t+--------------------------------------------------------------+\n";
        cout << "\t\t\t|                                                              |\n";
        cout << "\t\t\t|       [1]  Show Currency List                                |\n";
        cout << "\t\t\t|       [2]  Find Currency                                     |\n";
        cout << "\t\t\t|       [3]  Update Rate                                       |\n";
        cout << "\t\t\t|       [4]  Currency Calculator                               |\n";
        cout << "\t\t\t|       [5]  Main Menu                                         |\n";
        cout << "\t\t\t|                                                              |\n";
        cout << "\t\t\t+--------------------------------------------------------------+\n";

        _PerfromMainMenueOption((enCurrenciesOptions)_ReadMainMenueOption());
    }

};
