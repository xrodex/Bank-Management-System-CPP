#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <limits>
#include "clsString.h"
#include "clsDate.h"
#include "clsPeriod.h"

class clsInputValidate
{
public:
	template <typename T>
	static bool IsNumberBetween(T Number, T From, T To)
	{
		if (From > To)
		{
			T Temp = From;
			From = To;
			To = Temp;
		}
		return (Number >= From && Number <= To);
	}


	template <typename T>
	static T ReadNumber(string ErrorMessage = "\t\t\t  [ ERROR ]   Invalid number. Enter it again : ")
	{
		T Number;
		while (!(cin >> Number))
		{
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cout << ErrorMessage;
		}
		return Number;
	}

	template <typename T>
	static T ReadNumberBetween(T From, T To, string ErrorMessage = "\t\t\t  [ ERROR ]   Number out of range. Enter it again : ")
	{
		T Number = ReadNumber<T>();

		while (!IsNumberBetween(Number, From, To))
		{
			cout << ErrorMessage;
			Number = ReadNumber<T>();
		}
		return Number;
	}
	static bool IsDateBetween(clsDate Date, clsDate From, clsDate To)
	{
		if ((clsDate::IsDate1AfterDate2(Date, From) || clsDate::IsDate1EqualDate2(Date, From))
			&&
			(clsDate::IsDate1BeforeDate2(Date, To) || clsDate::IsDate1EqualDate2(Date, To)))
		{
			return true;
		}

		if ((clsDate::IsDate1AfterDate2(Date, To) || clsDate::IsDate1EqualDate2(Date, To))
			&&
			(clsDate::IsDate1BeforeDate2(Date, From) || clsDate::IsDate1EqualDate2(Date, From)))
		{
			return true;
		}

		return false;
	}

	static bool IsValideDate(clsDate Date)
	{
		return clsDate::IsValidDate(Date);
	}

	static string ReadString()
	{
		string S1 = "";
		getline(cin >> ws, S1);
		return S1;
	}

	static clsDate ReadFullDate()
	{
		short Day = ReadNumber<short>();
		short Month = ReadNumber<short>();
		short Year = ReadNumber<short>();

		return clsDate(Day, Month, Year);
	}

	static clsPeriod ReadPeriod()
	{
		cout << "\n\t\t\t  Enter the start date (day, month, year) :\n";
		clsDate StartDate = ReadFullDate();

		cout << "\n\t\t\t  Enter the end date (day, month, year) :\n";
		clsDate EndDate = ReadFullDate();

		return clsPeriod(StartDate, EndDate);
	}

	static vector<string> ReadStringVector()
	{
		string S1;
		vector<string> vStr;

		cout << "\t\t\t  How many strings do you want to add : ";
		int Answer = ReadNumber<int>();
		while (Answer < 0)
		{
			cout << "\t\t\t  How many strings do you want to add : ";
			Answer = ReadNumber<int>();
		}

		cout << "\n\t\t\t  Enter your strings, one per line :\n\n";

		for (int i = 0; i < Answer; i++)
		{
			getline(cin >> ws, S1);
			vStr.push_back(S1);
		}

		return vStr;
	}
};