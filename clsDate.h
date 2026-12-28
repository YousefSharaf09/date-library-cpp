#pragma once
#include<iostream>
#include<cstdio>
#include<ctime>
#include<string>
#include<vector>
using namespace std;
class clsDate {
private:
	short _Year = 1900;
	short _Month = 1;
	short _Day = 1;

public:
//--constructors--
	clsDate()
	{
		time_t t = time(0);
		tm *now = localtime(&t);
		_Day = now->tm_mday;
		_Month = now->tm_mon+1;
		_Year = now->tm_year + 1900;
	};
	clsDate(string Date)
	{
		vector<string> vDate = Split_String(Date, "/");

		_Day = stoi(vDate[0]);
		_Month = stoi(vDate[1]);
		_Year = stoi(vDate[2]);
	}
	clsDate(short Day,short Month,short Year)
	{
			_Day = Day;
			_Month = Month;
			_Year = Year;
	};
	clsDate (short DayOrderInYear,short Year)
	{
		*this = ConvertNumeberOfDayesIntoDate(Year, DayOrderInYear);
	}
//--since we have three properties lets make set and get to them,and add the description.--
void Set_Day(short Day)
{
	_Day = Day;
}
short Get_Day()
{
	return _Day;
}


void Set_year(short Year)
{
	_Year = Year;
}
short Get_Year()
{
	return _Year;
}


void Set_Month(short Month)
{
	_Month = Month;
}
short Get_Month()
{
	return _Month;
}

//---------property set and property get-----------

	void Print()
{
	cout << DateToString()<<endl;
}
	
	static bool IsValidDate(clsDate Date)
	{
		return !((Date._Month > 12) || (Date._Month<1) 
				|| (Date._Day > NumberOfDaysInMonth(Date._Month, Date._Year)) || (Date._Day<1));
	}
	bool IsValidDate()
	{
		return IsValidDate(*this);
	}

	static string DateToString(clsDate Date)
	{
		return to_string(Date._Day) + '/' + to_string(Date._Month) + '/' + to_string(Date._Year);
	}
	string DateToString()
	{
		return DateToString(*this);
	}
	
	static bool IsLeapYear(int Year)
	{
		return (Year % 400 == 0) || (Year % 100 != 0 && Year % 4 == 0);
	}
	bool IsLeapYear()
	{
		return IsLeapYear(_Year);
	}

	static short NumberOfDaysInMonth(short month, short year)
	{
		if (month > 12 || month < 1)
			return 0;

		short DaysOfMonths[12] = { 31,28,31,30,31,30,31,31,30,31,30,31 };

		return month == 2 ? (IsLeapYear(year) ? 29 : 28) : DaysOfMonths[month - 1];
	}  
	short NumberOfDaysInMonth()
	{
		return NumberOfDaysInMonth(_Month, _Year);
	}
	
	static short DayOfWeek_Index(short year, short month, short day)
	{
		short a = (14 - month) / 12;
		short y = year - a;
		short m = month + 12 * a - 2;

		return (day + y + (y / 4) - (y / 100) + (y / 400) + ((31 * m) / 12)) % 7;
	}
	short DayOfWeek_Index()
	{
		return DayOfWeek_Index(_Year, _Month, _Day);
	}
	
	static short DayOfWeekIndex(clsDate Date)
	{
		short a = (14 - Date._Month) / 12;
		short y = Date._Year - a;
		short m = Date._Month + 12 * a - 2;

		return (Date._Day + y + (y / 4) - (y / 100) + (y / 400) + ((31 * m) / 12)) % 7;
	}
	short DayOfWeekIndex()
	{
		return DayOfWeekIndex(*this);
	}

	static short DaysUntilEndOfWeek(clsDate Date)
	{
		return 6 - DayOfWeekIndex(Date);
	}
	short DaysUntilEndOfWeek()
	{
		return 6 - DayOfWeekIndex();
	}

	static bool IsWeekEnd(clsDate Date)
	{
		return DayOfWeekIndex(Date) == 6 || DayOfWeekIndex(Date) == 0;
	}
	bool IsWeekEnd()
	{
		return IsWeekEnd(*this);
	}

	static bool IsBusinessDay(clsDate Date)
	{
		return !IsWeekEnd(Date);
	}
	bool IsBusinessDay()
	{
		return !IsWeekEnd(*this);
	}

	static bool IsEndOfWeek(clsDate Date)
	{
		return DayOfWeekIndex(Date) == 6;
	}
	bool IsEndOfWeek()
	{
		return IsEndOfWeek(*this);
	}

	static bool IsLastDayInMonth(clsDate Date)
	{
		return Date._Day == NumberOfDaysInMonth(Date._Month, Date._Year);
	}
	bool IsLastDayInMonth()
	{
		return IsLastDayInMonth(*this);
	}

	static bool IsLastMonthInYear(short Month)
	{
		return Month == 12;
	}
	bool IsLastMonthInYear()
	{
		return IsLastMonthInYear(_Month);
	}

	static void IncreaseDateByOne(clsDate &Date)
	{
		if (IsLastDayInMonth(Date))
		{
			if (IsLastMonthInYear(Date._Month))
			{
				++Date._Year;
				Date._Month = 1;
				Date._Day = 1;
			}
			else
			{
				++Date._Month;
				Date._Day = 1;
			}
		}
		else
			++Date._Day;

	}
    void IncreaseDateByOne()
	{
		IncreaseDateByOne(*this);
	}

	static clsDate IncreaseDateBy_X_Days(short DaysToAdd, clsDate Date)
	{
		for (short i = 0; i < DaysToAdd; ++i)
		{
			++Date._Day;

			if (Date._Day > NumberOfDaysInMonth(Date._Month, Date._Year))
			{
				Date._Month == 12 ? (Date._Month = 1, Date._Day = 1, ++Date._Year) : (++Date._Month, Date._Day = 1);
			}
		}
		return Date;
	}
	clsDate IncreaseDateBy_X_Days(short DaysToAdd)
	{
		return IncreaseDateBy_X_Days(DaysToAdd, *this);
	}

	static clsDate VacationDate(clsDate Date, short VacationDays)
	{
		while (VacationDays > 0)
		{
			if (IsBusinessDay(Date))
				--VacationDays;

			IncreaseDateByOne(Date);
		}
		return Date;
	}
	clsDate VacationDate(short VacationDays)
	{
		return VacationDate(*this, VacationDays);
	}

	static clsDate IncreaseDateByOneWeek(clsDate &Date)
	{
		for (short i = 0; i < 7; ++i)
		{
			IncreaseDateByOne(Date);
		}
		return Date;
	}
	void IncreaseDateByOneWeek()
	{
		IncreaseDateByOneWeek(*this);
	}
	
	static clsDate IncreaseDateBy_X_Week(short WeeksToAdd, clsDate &Date)
	{
		for (short i = 0; i < WeeksToAdd; ++i)
		{
			Date = IncreaseDateByOneWeek(Date);
		}
		return Date;
	}
	void IncreaseDateBy_X_Week(short WeeksToAdd)
	{
		IncreaseDateBy_X_Week(WeeksToAdd, *this);
	}

	static bool IsDate1BeforeDate2(clsDate Date1, clsDate Date2)
	{
		return (Date1._Year < Date2._Year) ? true : ((Date1._Year ==
			Date2._Year) ? (Date1._Month < Date2._Month ? true : (Date1._Month ==
				Date2._Month ? Date1._Day < Date2._Day : false)) : false);
	}
	bool IsDate1BeforeDate2(clsDate Date2)
	{
		return IsDate1BeforeDate2(*this, Date2);
	}

//--------------Year, month and calendar information-----------------

	static short DaysInYear(int year)
	{
		return IsLeapYear(year) ? 366 : 365;
	}

	static int HoursInYear(int year)
	{
		return DaysInYear(year) * 24;
	}

	static int MinuitsInYear(int year)
	{
		return HoursInYear(year) * 60;
	}

	static int SecondsInYear(int year)
	{
		return MinuitsInYear(year) * 60;
	}

	static int numberofHoursInMonth(short month, short year)
	{
		return NumberOfDaysInMonth(month, year) * 24;
	}

	static int NumberOfMinInMonth(short month, short year)
	{
		return numberofHoursInMonth(month, year) * 60;
	}

	static int NumberOfSecondsInMonth(short month, short year)
	{
		return NumberOfMinInMonth(month, year) * 60;
	}

	static string DayShortName(short DayindexInWeek)
	{
		string arrWeekDays[] = { "Sun","Mon","Tue","Wed","Thu","Fri","Sat" };

		return arrWeekDays[DayindexInWeek];
	}

	static string MonthShortName(short MonthNumber)
	{
		string arrMonthName[] = { "Jan","Feb","Mar","Apr","May","Jun","Jul","Aug","Sep","Oct","Nov","Dec" };

		return arrMonthName[MonthNumber - 1];
	}

	static void PrintMonthCalender(short month, short year)
	{

		short NumberOfDays = NumberOfDaysInMonth(month, year);

		printf("\n\n-----------------%s------------------\n", MonthShortName(month).c_str());

		printf("  Sun  Mon  Tue  Wed  Thu  Fri  Sat\n");

		short current = DayOfWeek_Index(year, month, 1);

		short i;

		for (i = 0; i < current; ++i)
			printf("     ");

		for (short j = 1; j <= NumberOfDays; ++j)
		{
			printf("%5d", j);

			if (++i == 7)
			{
				i = 0;
				printf("\n");
			}
		}
		printf("\n--------------------------------------\n");
	}

	static void PrintYearCalender(short year)
	{
		printf("\n _________________________________\n\n");
		printf("          Calendar - %d\n", year);
		printf(" _________________________________\n");

		for (short i = 1; i <= 12; ++i)
		{
			PrintMonthCalender(i, year);
			printf("\n\n");
		}
	}

	static short NumberOfDaysInYear_UntilDate(short Year, short Month, short Day)
	{
		short NumberOfDays = 0;

		for (short i = 1; i < Month; ++i)
		{
			NumberOfDays += NumberOfDaysInMonth(i, Year);
		}

		return NumberOfDays + Day;
	}

	void PrintMonthCalender()
	{
		PrintMonthCalender(_Month, _Year);
	}
	void PrintYearCalender()
	{
		PrintYearCalender(_Year);
	}

	static short NumberOfDaysInYear_UntilDate(clsDate Date)
	{
		return NumberOfDaysInYear_UntilDate(Date._Year, Date._Month, Date._Day);
	}
	short NumberOfDaysInYear_UntilDate()
	{
		return NumberOfDaysInYear_UntilDate(*this);
	}

	static clsDate ConvertNumeberOfDayesIntoDate(short Year, short DateOrderInYear)
	{
		return AddDayToDate(DateOrderInYear - 1, clsDate(1, 1, Year));
	}

	static short DaysUntilEndOfMonth(clsDate Date)
	{
		return NumberOfDaysInMonth(Date._Month, Date._Year) - Date._Day;
	}
	short DaysUntilEndOfMonth()
	{
		return DaysUntilEndOfMonth(*this);
	}

	static short DaysUntilEndOfYear(clsDate Date)
	{
		return DaysInYear(Date._Year) - NumberOfDaysInYear_UntilDate(Date);
	}
	short DaysUntilEndOfYear()
	{
		return DaysUntilEndOfYear(*this);
	}

//--------------Increase date-----------------

	static clsDate AddDayToDate(int DaysToAdd, clsDate Date)
	{
		int RemainedDays = DaysToAdd + NumberOfDaysInYear_UntilDate(Date);

		Date._Month = 1;

		while (RemainedDays > NumberOfDaysInMonth(Date._Month, Date._Year))
		{
			RemainedDays -= NumberOfDaysInMonth(Date._Month, Date._Year);
			++Date._Month;

			if (Date._Month == 13)
			{
				++Date._Year;
				Date._Month = 1;
			}
		}

		Date._Day = RemainedDays;
		return Date;
	}
	void AddDayToDate(int DaysToAdd)
	{
		*this = AddDayToDate(DaysToAdd, *this);
	}

	static clsDate IncreaseDateByOneMonth(clsDate Date)
	{
		if (Date._Month == 12)
		{
			++Date._Year;
			Date._Month = 1;
		}
		else
		{
			++Date._Month;
		}

		if (Date._Day > NumberOfDaysInMonth(Date._Month, Date._Year))
			Date._Day = NumberOfDaysInMonth(Date._Month, Date._Year);

		return Date;
	}
	void IncreaseDateByOneMonth()
	{
		*this = IncreaseDateByOneMonth(*this);
	}

	static clsDate IncreaseDateBy_X_Month(short MonthsToAdd, clsDate Date)
	{
		for (short i = 0; i < MonthsToAdd; ++i)
		{
			Date = IncreaseDateByOneMonth(Date);
		}
		return Date;
	}
	void IncreaseDateBy_X_Month(short MonthsToAdd)
	{
		*this = IncreaseDateBy_X_Month(MonthsToAdd, *this);
	}

	static clsDate IncreaseDateBy_X_Year(short YearsToAdd, clsDate Date)
	{
		Date._Year += YearsToAdd;

		// 29 Feb does not exist in every year, so move to the last valid day.
		if (Date._Day > NumberOfDaysInMonth(Date._Month, Date._Year))
			Date._Day = NumberOfDaysInMonth(Date._Month, Date._Year);
		return Date;
	}
	void IncreaseDateBy_X_Year(short YearsToAdd)
	{
		*this = IncreaseDateBy_X_Year(YearsToAdd, *this);
	}

	static clsDate IncreaseDateBy_Year(clsDate Date)
	{
		return IncreaseDateBy_X_Year(1, Date);
	}
	void IncreaseDateBy_Year()
	{
		*this = IncreaseDateBy_Year(*this);
	}

	static clsDate IncreaseDateBy_X_Decade(short DecadesToAdd, clsDate Date)
	{
		return IncreaseDateBy_X_Year(10 * DecadesToAdd, Date);
	}
	void IncreaseDateBy_X_Decade(short DecadesToAdd)
	{
		*this = IncreaseDateBy_X_Decade(DecadesToAdd, *this);
	}

	static clsDate IncreaseDateBy_OneDecade(clsDate Date)
	{
		return IncreaseDateBy_X_Decade(1, Date);
	}
	void IncreaseDateBy_OneDecade()
	{
		*this = IncreaseDateBy_OneDecade(*this);
	}

//--------------Decrease date-----------------

	static clsDate DecreaseDateByOneDay(clsDate Date)
	{
		--Date._Day;
		if (Date._Day == 0)
		{
			--Date._Month;
			if (Date._Month == 0)
			{
				--Date._Year;
				Date._Month = 12;
			}
			Date._Day = NumberOfDaysInMonth(Date._Month, Date._Year);
		}
		return Date;
	}
	void DecreaseDateByOneDay()
	{
		*this = DecreaseDateByOneDay(*this);
	}

	static clsDate DecreaseDateBy_X_days(short NumberOfDays, clsDate Date)
	{
		for (short i = 0; i < NumberOfDays; ++i)
		{
			Date = DecreaseDateByOneDay(Date);
		}
		return Date;
	}
	void DecreaseDateBy_X_days(short NumberOfDays)
	{
		*this = DecreaseDateBy_X_days(NumberOfDays, *this);
	}

	static clsDate DecreaseDateByOneWeek(clsDate Date)
	{
		return DecreaseDateBy_X_days(7, Date);
	}
	void DecreaseDateByOneWeek()
	{
		*this = DecreaseDateByOneWeek(*this);
	}

	static clsDate DecreaseDateBy_X_Week(short NumberOfWeeks, clsDate Date)
	{
		for (short i = 0; i < NumberOfWeeks; ++i)
		{
			Date = DecreaseDateByOneWeek(Date);
		}
		return Date;
	}
	void DecreaseDateBy_X_Week(short NumberOfWeeks)
	{
		*this = DecreaseDateBy_X_Week(NumberOfWeeks, *this);
	}

	static clsDate DecreaseDateBy_Month(clsDate Date)
	{
		--Date._Month;
		if (Date._Month == 0)
		{
			Date._Month = 12;
			--Date._Year;
		}
		if (Date._Day > NumberOfDaysInMonth(Date._Month, Date._Year))
			Date._Day = NumberOfDaysInMonth(Date._Month, Date._Year);
		return Date;
	}
	void DecreaseDateBy_Month()
	{
		*this = DecreaseDateBy_Month(*this);
	}

	static clsDate DecreaseDateBy_X_Month(short NumberOfMonths, clsDate Date)
	{
		for (short i = 0; i < NumberOfMonths; ++i)
		{
			Date = DecreaseDateBy_Month(Date);
		}
		return Date;
	}
	void DecreaseDateBy_X_Month(short NumberOfMonths)
	{
		*this = DecreaseDateBy_X_Month(NumberOfMonths, *this);
	}

	static clsDate DecreaseDateBy_X_Years(short NumberOfYears, clsDate Date)
	{
		Date._Year -= NumberOfYears;

		// 29 Feb does not exist in every year, so move to the last valid day.
		if (Date._Day > NumberOfDaysInMonth(Date._Month, Date._Year))
			Date._Day = NumberOfDaysInMonth(Date._Month, Date._Year);
		return Date;
	}
	void DecreaseDateBy_X_Years(short NumberOfYears)
	{
		*this = DecreaseDateBy_X_Years(NumberOfYears, *this);
	}

	static clsDate DecreaseDateBy_Year(clsDate Date)
	{
		return DecreaseDateBy_X_Years(1, Date);
	}
	void DecreaseDateBy_Year()
	{
		*this = DecreaseDateBy_Year(*this);
	}

	static clsDate DecreaseDateBy_X_Decade(short NumberOfDecades, clsDate Date)
	{
		return DecreaseDateBy_X_Years(10 * NumberOfDecades, Date);
	}
	void DecreaseDateBy_X_Decade(short NumberOfDecades)
	{
		*this = DecreaseDateBy_X_Decade(NumberOfDecades, *this);
	}

	static clsDate DecreaseDateBy_Decade(clsDate Date)
	{
		return DecreaseDateBy_X_Decade(1, Date);
	}
	void DecreaseDateBy_Decade()
	{
		*this = DecreaseDateBy_Decade(*this);
	}

//--------------Compare dates-----------------

	static bool IsDate1equalToDate2(clsDate Date1, clsDate Date2)
	{
		return Date1._Year == Date2._Year && Date1._Month == Date2._Month && Date1._Day == Date2._Day;
	}
	bool IsDate1equalToDate2(clsDate Date2)
	{
		return IsDate1equalToDate2(*this, Date2);
	}

	static bool IsDate1AfterDate2(clsDate Date1, clsDate Date2)
	{
		return (!IsDate1BeforeDate2(Date1, Date2) && !IsDate1equalToDate2(Date1, Date2));
	}
	bool IsDate1AfterDate2(clsDate Date2)
	{
		return IsDate1AfterDate2(*this, Date2);
	}

	enum enDateComaprison{Before=-1,Equal,After};
	static enDateComaprison CompareDate(clsDate Date1, clsDate Date2)
	{
		if (IsDate1BeforeDate2(Date1, Date2))
			return enDateComaprison::Before;

		if (IsDate1equalToDate2(Date1, Date2))
			return enDateComaprison::Equal;

		return enDateComaprison::After;
	}
	enDateComaprison CompareDate(clsDate Date2)
	{
		return CompareDate(*this, Date2);
	}

//--------------Difference between dates-----------------

	static int DaysBetween2Years(short Year1, short Year2)
	{
		if (Year1 > Year2)
		{
			std::swap(Year1, Year2);
		}

		int Days = 0;

		while (Year1 < Year2)
		{
			Days += IsLeapYear(Year1) ? 366 : 365;
			++Year1;
		}
		return Days;
	}
	// Negative when Date1 is after Date2.
	static int DaysBetween2Dates(clsDate Date1, clsDate Date2, bool IncludeEndDay = true)
	{
		short SwapMultiplier = 1;

		if (IsDate1AfterDate2(Date1, Date2))
		{
			std::swap(Date1, Date2);
			SwapMultiplier = -1;
		}

		int DayDifference = NumberOfDaysInYear_UntilDate(Date2)
			+ DaysBetween2Years(Date1._Year, Date2._Year)
			- NumberOfDaysInYear_UntilDate(Date1);

		if (IncludeEndDay)
			++DayDifference;

		return DayDifference * SwapMultiplier;
	}
	int DaysBetween2Dates(clsDate Date2, bool IncludeEndDay = true)
	{
		return DaysBetween2Dates(*this, Date2, IncludeEndDay);
	}

	static int DaysBetween2DatesAlwaysPostive(clsDate Date1, clsDate Date2, bool IncludeEndDay = true)
	{
		int Days = DaysBetween2Dates(Date1, Date2, IncludeEndDay);
		return Days < 0 ? -Days : Days;
	}
	int DaysBetween2DatesAlwaysPostive(clsDate Date2, bool IncludeEndDay = true)
	{
		return DaysBetween2DatesAlwaysPostive(*this, Date2, IncludeEndDay);
	}

	// Counts the business days from Date1 up to (not including) Date2.
	static short calculateVacationDays(clsDate Date1, clsDate Date2)
	{
		short DayCounter = 0;

		while (IsDate1BeforeDate2(Date1, Date2))
		{
			if (IsBusinessDay(Date1))
				++DayCounter;

			IncreaseDateByOne(Date1);
		}
		return DayCounter;
	}
	short calculateVacationDays(clsDate Date2)
	{
		return calculateVacationDays(*this, Date2);
	}

//--------------Text and formatting-----------------

	static string NumberToText(int Number)
	{
		if (Number == 0)
		{
			return "";
		}
		if (Number >= 1 && Number <= 19)
		{
			string arr[] = { "",
			"One","Two","Three","Four","Five","Six","Seven",
			"Eight","Nine","Ten","Eleven","Twelve","Thirteen","Fourteen",
			"Fifteen","Sixteen","Seventeen","Eighteen","Nineteen" };
			return arr[Number] + " ";
		}
		if (Number >= 20 && Number <= 99)
		{
			string arr[] = {
			"","","Twenty","Thirty","Forty","Fifty","Sixty","Seventy","Eighty"
			,"Ninety" };
			return arr[Number / 10] + " " + NumberToText(Number % 10);
		}
		if (Number >= 100 && Number <= 199)
		{
			return "One Hundred " + NumberToText(Number % 100);
		}
		if (Number >= 200 && Number <= 999)
		{
			return NumberToText(Number / 100) + "Hundred " +
				NumberToText(Number % 100);
		}
		if (Number >= 1000 && Number <= 1999)
		{
			return "One Thousand " + NumberToText(Number % 1000);
		}
		if (Number >= 2000 && Number <= 999999)
		{
			return NumberToText(Number / 1000) + "Thousand " +
				NumberToText(Number % 1000);
		}
		if (Number >= 1000000 && Number <= 1999999)
		{
			return "One Million " + NumberToText(Number % 1000000);
		}
		if (Number >= 2000000 && Number <= 999999999)
		{
			return NumberToText(Number / 1000000) + "Million " +
				NumberToText(Number % 1000000);
		}
		if (Number >= 1000000000 && Number <= 1999999999)
		{
			return "One Billion " + NumberToText(Number %
				1000000000);
		}
		else
		{
			return NumberToText(Number / 1000000000) + "Billion " +
				NumberToText(Number % 1000000000);
		}
	}


	static vector <string> Split_String(string s1, string DeliMeter)
	{
		vector <string> words;
		string sword;
		size_t pos = 0;
		while ((pos = s1.find(DeliMeter)) != std::string::npos)
		{
			sword = s1.substr(0, pos); // from 0 (index) to the position (count not index)
			// pos (index) of the delimeter is okay as index of delimeter is calculated 
			if (sword != "")
			{
				words.push_back(sword);
			}
			s1.erase(0, pos + DeliMeter.length());
		}
		if (s1 != "")
		{
			words.push_back(s1);
		}
		return words;
	}
	static clsDate stringToDate(string strDate)
	{
		return clsDate(strDate);
	}

	static string ReplaceWordInString(string S1,string sToReplace,string ReplaceBy)
	{
		size_t Pos=0;
		
		while ((Pos = S1.find(sToReplace,Pos)) != string::npos)
		{
			S1.replace(Pos, sToReplace.length(), ReplaceBy);

			Pos += ReplaceBy.length();
		}
		return S1;
	}
	static string FormatDate(clsDate Date, string Format="dd/mm/yyyy")
	{
		string Final_Format = Format;

		Final_Format = ReplaceWordInString(Final_Format, "dd", to_string(Date._Day));
		Final_Format = ReplaceWordInString(Final_Format, "mm", to_string(Date._Month));
		Final_Format = ReplaceWordInString(Final_Format, "yyyy", to_string(Date._Year));

		return Final_Format;
	}
	string FormatDate(string Format="dd/mm/yyyy")
	{
		return FormatDate(*this, Format);
	}

//--------------Read from the user-----------------

	static string ReadStringDate(string Message)
	{
		string DateString;
		cout << Message;
		getline(cin >> ws, DateString);
		return DateString;
	}

	static short ReadDay()
	{
		short Day;
		cout << "\nPlease enter a Day? ";
		cin >> Day;
		return Day;
	}
	static short ReadMonth()
	{
		short Month;
		cout << "\nPlease enter a Month? ";
		cin >> Month;
		return Month;
	}
	static short ReadYear()
	{
		short Year;
		cout << "\nPlease enter a Year? ";
		cin >> Year;
		return Year;
	}
	static clsDate ReadFullDate()
	{
		clsDate Date;
		Date._Day = ReadDay();
		Date._Month = ReadMonth();
		Date._Year = ReadYear();
		return Date;
	}
	static short ReadDaysToAdd()
	{
		short Days;
		cout << "\nHow many days to add? ";
		cin >> Days;
		return Days;
	}
};
