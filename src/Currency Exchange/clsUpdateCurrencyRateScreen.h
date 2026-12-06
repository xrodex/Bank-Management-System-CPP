#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsCurrency.h"
#include "clsInputValidate.h"

class clsUpdateCurrencyRateScreen :protected clsScreen
{
private:

    static float _ReadRate()
    {
        float NewRate = 0;

        cout << "\t\t\t  New Rate        : ";

        NewRate = clsInputValidate::ReadNumber<float>();
        return NewRate;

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

public:

    static void ShowUpdateCurrencyRateScreen()
    {
        _DrawScreenHeader("UPDATE CURRENCY RATE");

        string Code = "";

        cout << "\t\t\t  Currency Code   : ";
        Code = clsInputValidate::ReadString();

        while (!clsCurrency::IsCurrencyExist(Code))
        {
            cout << "\n\t\t\t  [ ERROR ]   Currency was not found. Try again.\n\n\t\t\t  Currency Code   : ";
            Code = clsInputValidate::ReadString();
        }

        clsCurrency C1 = clsCurrency::FindByCode(Code);
        _PrintCurrency(C1);

        cout << "\n\t\t\t  Update the rate of this currency? [Y/N] : ";

        char Answer = 'n';
        cin >> Answer;

        if (Answer == 'y' || Answer == 'Y')
        {
            cout << "\n\t\t\t+-- UPDATE CURRENCY RATE --------------------------------------+";
            cout << "\n\n";

            C1.UpdateRate(_ReadRate());

            cout << "\n\t\t\t+--------------------------------------------------------------+\n";
            cout << "\t\t\t| [ SUCCESS ] Currency rate updated successfully.              |\n";
            cout << "\t\t\t+--------------------------------------------------------------+\n";

            _PrintCurrency(C1);
        }
    }
};
