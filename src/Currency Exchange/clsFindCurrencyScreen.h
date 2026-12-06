#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsCurrency.h"

class clsFindCurrencyScreen :protected clsScreen
{
private:

    enum enFindOption
    {
        eByCode = 1,
        eByCountry = 2
    };

    static short _ReadSearchOption()
    {
        cout << "\t\t\t+--------------------------------------------------------------+\n";
        cout << "\t\t\t|                                                              |\n";
        cout << "\t\t\t|       [1]  Search by Code                                    |\n";
        cout << "\t\t\t|       [2]  Search by Country                                 |\n";
        cout << "\t\t\t|                                                              |\n";
        cout << "\t\t\t+--------------------------------------------------------------+\n";

        cout << "\n\t\t\t  Select an option [1-2] : ";

        return clsInputValidate::ReadNumberBetween<short>(1, 2, "\t\t\t  [ ERROR ]   Enter a number from 1 to 2 : ");
    }

    static void _PrintCurrency(clsCurrency Currency)
    {
        cout << "\n\t\t\t+-- CURRENCY CARD ---------------------------------------------+\n";
        cout << "\t\t\t| Country         : " << left << setw(42) << Currency.Country() << " |\n";
        cout << "\t\t\t| Code            : " << left << setw(42) << Currency.CurrencyCode() << " |\n";
        cout << "\t\t\t| Name            : " << left << setw(42) << Currency.CurrencyName() << " |\n";
        cout << "\t\t\t| Rate (1 USD)    : " << left << setw(42) << fixed << setprecision(4) << Currency.Rate() << " |\n";
        cout << "\t\t\t+--------------------------------------------------------------+\n";
    }

    static void _ShowResults(clsCurrency Currency)
    {
        if (!Currency.IsEmpty())
        {
            cout << "\n\t\t\t+--------------------------------------------------------------+\n";
            cout << "\t\t\t| [ SUCCESS ] Currency found.                                  |\n";
            cout << "\t\t\t+--------------------------------------------------------------+\n";
            _PrintCurrency(Currency);
        }
        else
        {
            cout << "\n\t\t\t+--------------------------------------------------------------+\n";
            cout << "\t\t\t| [ ERROR ]   Currency was not found.                          |\n";
            cout << "\t\t\t+--------------------------------------------------------------+\n";
        }
    }

public:

    static void ShowFindCurrencyScreen()
    {
        _DrawScreenHeader("FIND CURRENCY");

        short Choice = _ReadSearchOption();

        if (Choice == enFindOption::eByCode)
        {
            string Code = "";

            cout << "\n\t\t\t  Currency Code   : ";
            Code = clsInputValidate::ReadString();

            clsCurrency Currency = clsCurrency::FindByCode(Code);
            _ShowResults(Currency);
        }
        else
        {
            string Country = "";

            cout << "\n\t\t\t  Country         : ";
            Country = clsInputValidate::ReadString();

            clsCurrency Currency = clsCurrency::FindByCountry(Country);
            _ShowResults(Currency);
        }
    }

};
