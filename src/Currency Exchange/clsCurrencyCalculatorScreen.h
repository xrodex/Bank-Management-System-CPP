#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsCurrency.h"
#include "clsInputValidate.h"

class clsCurrencyCalculatorScreen :protected clsScreen

{
private:

    static float _ReadAmount()
    {
        cout << "\t\t\t  Amount          : ";
        float Amount = clsInputValidate::ReadNumber<float>();

        return Amount;
    }

    static clsCurrency _GetCurrency(string Message)
    {
        string CurrencyCode;
        cout << Message;

        CurrencyCode = clsInputValidate::ReadString();

        while (!clsCurrency::IsCurrencyExist(CurrencyCode))
        {
            cout << "\n\t\t\t  [ ERROR ]   Currency was not found. Try again.\n\n" << Message;
            CurrencyCode = clsInputValidate::ReadString();
        }

        clsCurrency Currency = clsCurrency::FindByCode(CurrencyCode);
        return Currency;
    }

    static void _PrintCurrencyCard(clsCurrency Currency, string Title = "CURRENCY CARD")
    {
        string Bar = "-- " + Title + " ";

        cout << "\n\t\t\t+" << Bar << string(62 - Bar.length(), '-') << "+\n";
        cout << "\t\t\t| Country         : " << left << setw(42) << Currency.Country() << " |\n";
        cout << "\t\t\t| Code            : " << left << setw(42) << Currency.CurrencyCode() << " |\n";
        cout << "\t\t\t| Name            : " << left << setw(42) << Currency.CurrencyName() << " |\n";
        cout << "\t\t\t| Rate (1 USD)    : " << left << setw(42) << fixed << setprecision(4) << Currency.Rate() << " |\n";
        cout << "\t\t\t+--------------------------------------------------------------+\n";
    }

    static void _PrintCalculationsResults(float Amount, clsCurrency Currency1, clsCurrency Currency2)
    {
        _PrintCurrencyCard(Currency1, "CONVERT FROM");

        float AmountInUSD = Currency1.ConvertToUSD(Amount);

        cout << "\n\t\t\t  Amount          : " << fixed << setprecision(2) << Amount << " " << Currency1.CurrencyCode() << "\n";
        cout << "\t\t\t  Equals          : " << AmountInUSD << " USD\n";

        if (Currency2.CurrencyCode() == "USD")
        {
            return;
        }

        _PrintCurrencyCard(Currency2, "CONVERT TO");

        float AmountInCurrrency2 = Currency1.ConvertToOtherCurrency(Amount, Currency2);

        cout << "\n\t\t\t  Result          : " << fixed << setprecision(2) << Amount << " " << Currency1.CurrencyCode() << " = " << AmountInCurrrency2 << " " << Currency2.CurrencyCode();
    }

public:

    static void ShowCurrencyCalculatorScreen()
    {
        char Continue = 'y';

        while (Continue == 'y' || Continue == 'Y')
        {
            system("cls");

            _DrawScreenHeader("CURRENCY CALCULATOR");

            clsCurrency CurrencyFrom = _GetCurrency("\t\t\t  From Currency   : ");
            clsCurrency CurrencyTo = _GetCurrency("\t\t\t  To Currency     : ");
            float Amount = _ReadAmount();

            _PrintCalculationsResults(Amount, CurrencyFrom, CurrencyTo);

            cout << "\n\n\t\t\t  Another calculation? [Y/N] : ";
            cin >> Continue;
        }
    }
};
