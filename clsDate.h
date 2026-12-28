#pragma Once
#include<iostream>
#include<cstdlib>
#include<cctype>
#include<string>
#include<vector>
#include<fstream>
#include<iomanip>
using namespace std;
class clsDate {
private:
	short _Year = 1;
	short _Month = 1;
	short _Day = 1900;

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
		stDate Date = ConvertNumeberOfDayesIntoDate(Year, DayOrderInYear);
		_Year = Date._Year;
		_Month = Date._Month;
		_Day = Date._Day;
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
		if (month > 12 || month < 0)
			return 0;

		short DaysOfMonths[12] = { 31,28,31,30,31,31,30,31,30,31,30,31 };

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

//--------------Upper Already Modified-----------------

	string ReadStringDate(string Message)
		{
            string DateString;
            cout << Message;
            getline(cin >> ws, DateString);
            return DateString;
		};
	string NumberToText(int Number)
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
			return NumberToText(Number / 1000) + "Thousands " +
				NumberToText(Number % 1000);
		}
		if (Number >= 1000000 && Number <= 1999999)
		{
			return "One Million " + NumberToText(Number % 1000000);
		}
		if (Number >= 2000000 && Number <= 999999999)
		{
			return NumberToText(Number / 1000000) + "Millions " +
				NumberToText(Number % 1000000);
		}
		if (Number >= 1000000000 && Number <= 1999999999)
		{
			return "One Billion " + NumberToText(Number %
				1000000000);
		}
		else
		{
			return NumberToText(Number / 1000000000) + "Billions " +
				NumberToText(Number % 1000000000);
		}
	}

	
	short DaysInYear(int year)
	{
		return IsLeapYear(year) ? 366 : 365;
	}

	int HoursInYear(int year)
	{
		return DaysInYear(year) * 24;
	}

	int MinuitsInYear(int year)
	{
		return HoursInYear(year) * 60;
	}

	int SecondsInYear(int year)
	{
		return MinuitsInYear(year) * 60;
	}

	int numberofHoursInMonth(short month, short year)
	{
		return NumberOfDaysInMonth(month, year) * 24;
	}

	int NumberOfMinInMonth(short month, short year)
	{
		return numberofHoursInMonth(month, year) * 60;
	}

	int NumberOfSecondsInMonth(short month, short year)
	{
		return NumberOfMinInMonth(month, year) * 60;
	}

	short DayOfWeekIndex(short year, short month, short day)
	{
		short a = (14 - month) / 12;
		short y = year - a;
		short m = month + 12 * a - 2;

		return (day + y + (y / 4) - (y / 100) + (y / 400) + ((31 * m) / 12)) % 7;
	}

	string DayShortName(short DayindexInWeek)
	{
		string arrWeekDays[] = { "Sun","Mon","Tue","Wed","Thu","Fri","Sat" };

		return arrWeekDays[DayindexInWeek];
	}

	string MonthShortName(short MonthNumber)
	{
		string arrMonthName[] = { "Jan","Feb","Mar","Apr","May","Jun","Jul","Aug","Sep","Oct","Nov","Dec" };

		return arrMonthName[MonthNumber - 1];
	}

	void PrintMonthCalender(short month, short year)
	{

		short NumberOfDays = NumberOfDaysInMonth(month, year);

		printf("\n\n-----------------%s------------------\n", MonthShortName(month).c_str());

		printf("  Sun  Mon  Tue  Wed  Thu  Fri  Sat\n");

		short current = DayOfWeekIndex(year, month, 1);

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

	void PrintYearCalender(short year)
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

	short NumberOfDaysInYear_UntilDate(short Year, short Month, short Day)
	{
		short NumberOfDays = 0;

		for (short i = 1; i < Month; ++i)
		{
			NumberOfDays += NumberOfDaysInMonth(i, Year);
		}

		return NumberOfDays + Day;
	}

struct stDate
{
	short _Year = 1;
	short _Month = 1;
	short _Day = 1900;
};

	stDate ConvertNumeberOfDayesIntoDate(short Year, short DateOrderInYear)
	{
		stDate Date;

		Date._Year = Year;
		Date._Month = 1;

		short MonthDays = 0;

		short RemainingDays = DateOrderInYear;

		while (true)
		{
			MonthDays = NumberOfDaysInMonth(Date._Month, Year);

			if (MonthDays > RemainingDays)
			{
				RemainingDays -= MonthDays;
				++Date._Month;
			}
			else
			{
				Date._Day = RemainingDays;
				break;
			}
		}
		return Date;
	}

	stDate AddDayToDate(int DaysToAdd, stDate Date)
	{
		int RemainedDays = DaysToAdd + NumberOfDaysInYear_UntilDate(Date._Year, Date._Month, Date._Day);

		Date._Month = 1;
		Date._Day = 1;

		while (true)
		{
			short DaysofMonth = NumberOfDaysInMonth(Date._Month, Date._Year);

			if (RemainedDays > DaysofMonth)
			{
				RemainedDays -= DaysofMonth;
				++Date._Month;

				if (Date._Month == 13)
				{
					++Date._Year;
					Date._Month = 1;
				}
			}
			else
			{
				if (RemainedDays != 0)
				{
					Date._Day = RemainedDays;
				}
				break;
			}
		}

		return Date;
	}


	short ReadDay()
	{
		short Day;
		cout << "\nPlease enter a Day? ";
		cin >> Day;
		return Day;
	}
	short ReadMonth()
	{
		short Month;
		cout << "\nPlease enter a Month? ";
		cin >> Month;
		return Month;
	}
	short ReadYear()
	{
		short Year;
		cout << "\nPlease enter a Year? ";
		cin >> Year;
		return Year;
	}
	stDate ReadFullDate()
	{
		stDate Date;
		Date._Day = ReadDay();
		Date._Month = ReadMonth();
		Date._Year = ReadYear();
		return Date;
	}
	short ReadDaysToAdd()
	{
		short Days;
		cout << "\nHow many days to add? ";
		cin >> Days;
		return Days;
	}

	
	bool IsDate1equalToDate2(stDate Date1, stDate Date2)
	{
		return Date1._Year == Date2._Year ? (Date1._Month == Date2._Month ? (Date1._Day == Date2._Day ? true : false) : false) : false;
	}


	int DaysBetween2Years(short Year1, short Year2)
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
	int DaysBetween2DatesAlwaysPostive(stDate Date1, stDate Date2, bool IncludeEndDay = true)
	{
		if (!IsDate1BeforeDate2(Date1, Date2))
		{
			std::swap(Date1, Date2);
		}
		int DayDiffrence = NumberOfDaysInYear_UntilDate(Date2._Year, Date2._Month, Date2._Day)
			+ DaysBetween2Years(Date1._Year, Date2._Year)
			- NumberOfDaysInYear_UntilDate(Date1._Year, Date1._Month, Date1._Day);

		return (IncludeEndDay) ? ++DayDiffrence : DayDiffrence;
	}
	int DaysBetween2Dates(stDate Date1, stDate Date2, bool IncludeEndDay = true)
	{
		if (IsDate1equalToDate2(Date1, Date2))
		{
			return IncludeEndDay ? 1 : 0;
		}

		short SwapMultiplier = 1;

		if (!IsDate1BeforeDate2(Date1, Date2))
		{
			swap(Date1, Date2);
			SwapMultiplier = -1;
		}

		int DayDifference = NumberOfDaysInYear_UntilDate(Date2._Year, Date2._Month, Date2._Day)
			+ DaysBetween2Years(Date1._Year, Date2._Year)
			- NumberOfDaysInYear_UntilDate(Date1._Year, Date1._Month, Date1._Day);

		if (IncludeEndDay)
			++DayDifference;

		return  DayDifference * SwapMultiplier;
	}

	stDate DecreaseDateByOneDay(stDate& Date)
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
	stDate DecreaseDateBy_X_days(short NumberOfDays, stDate Date)
	{
		for (short i = 0; i < NumberOfDays; ++i)
		{
			DecreaseDateByOneDay(Date);
		}
		return Date;
	}

	stDate DecreaseDateByOneWeek(stDate& Date)
	{
		Date._Day -= 7;

		if (Date._Day <= 0)
		{
			--Date._Month;
			if (Date._Month == 0)
			{
				--Date._Year;
				Date._Month = 12;
			}
			Date._Day += NumberOfDaysInMonth(Date._Month, Date._Year);
		}
		return Date;
	}
	stDate DecreaseDateBy_X_Week(short NumberOfWeeks, stDate Date)
	{
		for (short i = 0; i < NumberOfWeeks; ++i)
		{
			DecreaseDateByOneWeek(Date);
		}
		return Date;
	}

	stDate DecreaseDateBy_Month(stDate& Date)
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
	stDate DecreaseDateBy_X_Month(short NumberOfMonths, stDate Date)
	{
		for (short i = 0; i < NumberOfMonths; ++i)
		{
			DecreaseDateBy_Month(Date);
		}
		return Date;
	}

	stDate DecreaseDateBy_Year(stDate Date)
	{
		--Date._Year;
		return	Date;
	}
	stDate DecreaseDateBy_X_Years(short NumberOfYears, stDate Date)
	{
		Date._Year -= NumberOfYears;
		return Date;
	}

	stDate DecreaseDateBy_Decade(stDate Date)
	{
		Date._Year -= 10;
		return	Date;
	}
	stDate DecreaseDateBy_X_Decade(short NumberOfDecades, stDate Date)
	{
		Date._Year -= 10 * NumberOfDecades;
		return	Date;
	}

	stDate IncreaseDateBy_One(stDate& Date)
	{
		++Date._Day;

		if (Date._Day > NumberOfDaysInMonth(Date._Month, Date._Year))
		{
			Date._Month == 12 ? (Date._Month = 1, Date._Day = 1, ++Date._Year) : (++Date._Month, Date._Day = 1);
		}

		return Date;
	}
	

	stDate IncreaseDateByOneMonth(stDate Date)
	{
		if (Date._Month == 12)
		{
			++Date._Year;
			Date._Day = 1;
		}
		else
		{
			++Date._Month;
		}

		short DaysInCurrrentMonth = NumberOfDaysInMonth(Date._Month, Date._Year);

		if (DaysInCurrrentMonth < Date._Day)
			Date._Day = DaysInCurrrentMonth;

		return Date;
	}
	stDate IncreaseDateBy_X_Month(short MonthsToAdd, stDate Date)
	{
		for (short i = 0; i < MonthsToAdd; ++i)
		{
			Date = IncreaseDateByOneMonth(Date);
		}
		return Date;
	}

	stDate IncreaseDateBy_Year(stDate Date)
	{
		Date._Year++;
		return Date;
	}
	stDate IncreaseDateBy_X_Year(short YearsToAdd, stDate Date)
	{
		Date._Year += YearsToAdd;
		return Date;
	}

	stDate IncreaseDateBy_OneDecade(stDate Date)
	{
		Date._Year += 10;
		return Date;
	}
	stDate IncreaseDateBy_X_Decade(short DecadesToAdd, stDate Date)
	{
		for (short i = 0; i < DecadesToAdd; ++i)
		{
			IncreaseDateBy_OneDecade(Date);
		}
		return Date;
	}

	
	short DaysUntilEndOfMonth(stDate Date)
	{
		return NumberOfDaysInMonth(Date._Month, Date._Year) - Date._Day;
	}
	short DaysUntilEndOfYear(stDate Date)
	{
		short DaysOfMonthsUntilLastOne = 0;
		for (short i = 1; i < Date._Month; ++i)
			DaysOfMonthsUntilLastOne += NumberOfDaysInMonth(i, Date._Year);

		return IsLeapYear(Date._Year) ? 366 - DaysOfMonthsUntilLastOne - Date._Day : 365 - DaysOfMonthsUntilLastOne - Date._Day;
	}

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

    bool IsDate1AfterDate2(stDate Date1, stDate Date2)
{
	return (!IsDate1BeforeDate2(Date1, Date2) && !IsDate1equalToDate2(Date1, Date2));
}

	enum enDateComaprison{Before=-1,Equal,After};
	enDateComaprison CompareDate(stDate Date1, stDate Date2)
	{
		if (IsDate1BeforeDate2(Date1, Date2))
			return enDateComaprison::Before;

		if (IsDate1equalToDate2(Date1, Date2))
			return enDateComaprison::Equal;

		return enDateComaprison::After;
	}
	struct stPeriod
	{
		stDate Start_Date;
		stDate End_Date;
	};
	bool IsOverlap_Periods(stPeriod Period_1, stPeriod Period_2)
	{
		if (CompareDate(Period_1.End_Date, Period_2.Start_Date) == enDateComaprison::Before
			|| CompareDate(Period_2.End_Date, Period_1.Start_Date) == enDateComaprison::Before)
			return false;

		return true;
	}
	stPeriod ReadPeriod()
	{
		stPeriod Period;
		cout << "\nEnter Start Date:\n";
		Period.Start_Date = ReadFullDate();
		cout << "\nEnter End Date:\n";
		Period.End_Date = ReadFullDate();
		return Period;
	}

	int DaysInPeriod(stPeriod period, bool includeEndDay=false)
	{
		return DaysBetween2Dates(period.Start_Date, period.End_Date, includeEndDay);
	}
	bool IsDateWithInPeriod(stPeriod Period, stDate Date)
	{
		return !(CompareDate(Date, Period.Start_Date) == enDateComaprison::Before
			|| CompareDate(Date, Period.End_Date) == enDateComaprison::After);
	}
	int GetOverLapDays(stPeriod period, stPeriod Period_2)
	{
		if (!IsOverlap_Periods(period, Period_2)) return 0;

		stDate* p1, *p2;

		if (CompareDate(period.Start_Date, Period_2.Start_Date) == enDateComaprison::After)
			p1 = &period.Start_Date;
		else
			p1 = &Period_2.Start_Date;
		
		if (CompareDate(period.End_Date, Period_2.End_Date) == enDateComaprison::Before)
			p2 = &period.End_Date;
		else
			p2 = &Period_2.End_Date;

		return DaysBetween2Dates(*p1, *p2,false);
	}

	
	vector <string> Split_String(string s1, string DeliMeter)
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
	stDate stringToDate(string strDate)
	{
		vector <string> vDateInfo = Split_String(strDate, "/");
		stDate Date;

		Date._Day = stoi(vDateInfo[0]);
		Date._Month = stoi(vDateInfo[1]);
		Date._Year = stoi(vDateInfo[2]);

		return Date;
	}

	string ReplaceWordInString(string S1,string sToReplace,string ReplaceBy)
	{
		size_t Pos=0;
		
		while ((Pos = S1.find(sToReplace,Pos)) != string::npos)
		{
			S1.replace(Pos, sToReplace.length(), ReplaceBy);

			Pos += ReplaceBy.length();
		}
		return S1;
	}
	string FormatDate(stDate Date, string Format="dd/mm/yyyy")
	{
		string Final_Format = Format;

		Final_Format = ReplaceWordInString(Final_Format, "dd", to_string(Date._Day));
		Final_Format = ReplaceWordInString(Final_Format, "mm", to_string(Date._Month));
		Final_Format = ReplaceWordInString(Final_Format, "yyyy", to_string(Date._Year));

		return Final_Format;
	}
};

