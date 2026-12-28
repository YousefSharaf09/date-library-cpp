#include "clsDate.h"
#include "clsPeriod.h"
#include <iostream>
using namespace std;

int main(void)
{
	cout << "Today: " << clsDate().DateToString() << "\n\n";

	clsDate Date1(31, 1, 2024);
	cout << "Date1:               " << Date1.DateToString() << " ("
		<< clsDate::DayShortName(Date1.DayOfWeekIndex()) << ")\n";
	cout << "Custom format:       " << Date1.FormatDate("yyyy-mm-dd") << "\n";
	cout << "Leap year:           " << (Date1.IsLeapYear() ? "Yes" : "No") << "\n";

	Date1.IncreaseDateByOneMonth();
	cout << "Plus one month:      " << Date1.DateToString() << "\n";

	Date1.IncreaseDateBy_Year();
	cout << "Plus one year:       " << Date1.DateToString() << "\n";

	clsDate Date2("25/12/2025");
	cout << "\nDate2:               " << Date2.DateToString() << "\n";
	cout << "Days between:        " << Date1.DaysBetween2Dates(Date2, false) << "\n";
	cout << "Day 100 of 2026:     " << clsDate(100, 2026).DateToString() << "\n";
	cout << "Year in words:       " << clsDate::NumberToText(2026) << "\n";

	clsPeriod Period1(clsDate(1, 6, 2026), clsDate(30, 6, 2026));
	clsPeriod Period2(clsDate(20, 6, 2026), clsDate(10, 7, 2026));
	cout << "\nPeriods overlap:     " << (Period1.IsOverlap_Periods(Period2) ? "Yes" : "No") << "\n";
	cout << "Overlap days:        " << Period1.GetOverLapDays(Period2) << "\n";

	Date2.PrintMonthCalender();

	return 0;
}
