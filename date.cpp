#include "date.h"

#include <stdexcept>

// Number of days in a month, including leap years
static int daysInMonth(int month, int year)
{
    switch(month)
    {
        case 2:
            if((year % 4 == 0 && year % 100 != 0) || year % 400 == 0)
            {
                return 29;
            }
            return 28;

        case 4:
        case 6:
        case 9:
        case 11:
            return 30;

        default:
            return 31;
    }
}

Date::Date()
{
    day = 1;
    month = 1;
    year = 2000;
}

Date::Date(int d, int m, int y)
{
    if(y <= 0 || m < 1 || m > 12 || d < 1 || d > daysInMonth(m, y))
    {
        throw std::invalid_argument("Invalid date.");
    }

    day = d;
    month = m;
    year = y;
}

int Date::getDay() const
{
    return day;
}

int Date::getMonth() const
{
    return month;
}

int Date::getYear() const
{
    return year;
}