# Date Library (C++)

A date library written from scratch in C++ with an object-oriented design. It handles date arithmetic, comparisons, calendars, business days and periods without using a ready-made date library for the calculations.

## Features

**`clsDate`**

- Create a date from today, `"25/12/2025"`, day/month/year, or the day number in a year
- Validate dates and check leap years
- Add or subtract days, weeks, months, years and decades. Month ends are handled, so 31 January plus one month gives the last day of February.
- Compare dates and count the days between them
- Business days, weekends and vacation dates
- Days left until the end of the week, month or year
- Print a month or a full year as a calendar
- Custom formats such as `yyyy-mm-dd`, and numbers written as words

**`clsPeriod`**

- Length of a period
- Check if two periods overlap, and by how many days
- Check if a date is inside a period

Most calculations come in two forms: a `static` function that takes the date, and a member function that works on the current object.

## Example

```cpp
#include "clsDate.h"
#include "clsPeriod.h"

clsDate Date1(31, 1, 2024);
Date1.IncreaseDateByOneMonth();
cout << Date1.DateToString();                          // 29/2/2024

clsDate Date2("25/12/2025");
cout << clsDate(28, 2, 2025).DaysBetween2Dates(Date2, false);   // 300

clsPeriod Period1(clsDate(1, 6, 2026), clsDate(30, 6, 2026));
clsPeriod Period2(clsDate(20, 6, 2026), clsDate(10, 7, 2026));
cout << Period1.GetOverLapDays(Period2);               // 10
```

`Date2.PrintMonthCalender()` prints:

```
-----------------Dec------------------
  Sun  Mon  Tue  Wed  Thu  Fri  Sat
         1    2    3    4    5    6
    7    8    9   10   11   12   13
   14   15   16   17   18   19   20
   21   22   23   24   25   26   27
   28   29   30   31
--------------------------------------
```

## Build and run

The library is header-only. `Main.cpp` is a short demo.

```bash
g++ -std=c++17 Main.cpp -o main
./main
```

## Files

| File | Purpose |
|---|---|
| `clsDate.h` | The date class |
| `clsPeriod.h` | A period between two dates |
| `Main.cpp` | Demo program |
