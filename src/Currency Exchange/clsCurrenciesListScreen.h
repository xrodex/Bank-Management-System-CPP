#pragma once

#include <iostream>
#include <iomanip>
#include <vector>
#include <string>
#include "clsScreen.h"
#include "clsCurrency.h"

using namespace std;

class clsCurrenciesListScreen : protected clsScreen
{
private:

    static void _PrintCurrencyRecordLine(clsCurrency Currency)
    {
        cout << "    | " << left << setw(26) << Currency.Country()
            << " | " << left << setw(6) << Currency.CurrencyCode()
            << " | " << left << setw(47) << Currency.CurrencyName()
            << " | " << right << setw(12) << fixed << setprecision(4) << Currency.Rate() << " |\n";
    }

public:

    static void ShowCurrenciesListScreen()
    {
        vector<clsCurrency> vCurrencies = clsCurrency::GetCurrenciesList();

        string Title = "CURRENCY LIST";
        string SubTitle = to_string(vCurrencies.size()) + " Currencies Available";

        _DrawScreenHeader(Title, SubTitle);

        string Border = "    +----------------------------+--------+-------------------------------------------------+--------------+\n";

        cout << Border;
        cout << "    | " << left << setw(26) << "Country"
            << " | " << left << setw(6) << "Code"
            << " | " << left << setw(47) << "Name"
            << " | " << right << setw(12) << "Rate (USD)" << " |\n";
        cout << Border;

        if (vCurrencies.size() == 0)
        {
            cout << "    | " << left << setw(100) << "No currencies available in the system." << " |\n";
        }
        else
        {
            for (clsCurrency Currency : vCurrencies)
            {
                _PrintCurrencyRecordLine(Currency);
            }
        }

        cout << Border;
    }
};
