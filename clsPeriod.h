#pragma once
#include "clsDate.h"

class clsPeriod {
private:
	clsDate _StartDate;
	clsDate _EndDate;

public:
	clsPeriod(clsDate StartDate, clsDate EndDate)
	{
		_StartDate = StartDate;
		_EndDate = EndDate;
	}

	void Set_StartDate(clsDate StartDate)
	{
		_StartDate = StartDate;
	}
	clsDate Get_StartDate()
	{
		return _StartDate;
	}

	void Set_EndDate(clsDate EndDate)
	{
		_EndDate = EndDate;
	}
	clsDate Get_EndDate()
	{
		return _EndDate;
	}

	static bool IsOverlap_Periods(clsPeriod Period_1, clsPeriod Period_2)
	{
		return !(clsDate::IsDate1BeforeDate2(Period_1._EndDate, Period_2._StartDate)
			|| clsDate::IsDate1BeforeDate2(Period_2._EndDate, Period_1._StartDate));
	}
	bool IsOverlap_Periods(clsPeriod Period_2)
	{
		return IsOverlap_Periods(*this, Period_2);
	}

	static int DaysInPeriod(clsPeriod Period, bool IncludeEndDay = false)
	{
		return clsDate::DaysBetween2Dates(Period._StartDate, Period._EndDate, IncludeEndDay);
	}
	int DaysInPeriod(bool IncludeEndDay = false)
	{
		return DaysInPeriod(*this, IncludeEndDay);
	}

	static bool IsDateWithInPeriod(clsPeriod Period, clsDate Date)
	{
		return !(clsDate::IsDate1BeforeDate2(Date, Period._StartDate)
			|| clsDate::IsDate1AfterDate2(Date, Period._EndDate));
	}
	bool IsDateWithInPeriod(clsDate Date)
	{
		return IsDateWithInPeriod(*this, Date);
	}

	// The end day is not counted, the same as DaysInPeriod.
	static int GetOverLapDays(clsPeriod Period_1, clsPeriod Period_2)
	{
		if (!IsOverlap_Periods(Period_1, Period_2))
			return 0;

		clsDate Start = clsDate::IsDate1AfterDate2(Period_1._StartDate, Period_2._StartDate)
			? Period_1._StartDate : Period_2._StartDate;

		clsDate End = clsDate::IsDate1BeforeDate2(Period_1._EndDate, Period_2._EndDate)
			? Period_1._EndDate : Period_2._EndDate;

		return clsDate::DaysBetween2Dates(Start, End, false);
	}
	int GetOverLapDays(clsPeriod Period_2)
	{
		return GetOverLapDays(*this, Period_2);
	}

	static clsPeriod ReadPeriod()
	{
		cout << "\nEnter Start Date:\n";
		clsDate StartDate = clsDate::ReadFullDate();
		cout << "\nEnter End Date:\n";
		clsDate EndDate = clsDate::ReadFullDate();
		return clsPeriod(StartDate, EndDate);
	}
};
