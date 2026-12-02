// DateUtils.cpp
// Implementation of the date helpers declared in DateUtils.h.

#include "DateUtils.h"
#include "StringUtils.h"
#include <ctime>
#include <sstream>
#include <iomanip>

// ---------------------------------------------------------------------------
// Private helpers (static = only visible inside this file)
// ---------------------------------------------------------------------------

// Counts days since Jan 1, 2000 (Jan 1, 2000 is day 0).
// Turning a date into a single number makes "days between two dates"
// a simple subtraction, even across months and years.
static int dayNumber(const DateTime& dt)
{
    int days = 0;
    for (int y = 2000; y < dt.year; y++)
    {
        days += DateUtils::isLeapYear(y) ? 366 : 365;
    }
    for (int m = 1; m < dt.month; m++)
    {
        days += DateUtils::daysInMonth(dt.year, m);
    }
    days += dt.day - 1;
    return days;
}

// Formats a number with at least two digits: 5 -> "05", 12 -> "12".
static std::string twoDigits(int n)
{
    std::ostringstream out;
    out << std::setw(2) << std::setfill('0') << n;
    return out.str();
}

// ---------------------------------------------------------------------------
// Public functions
// ---------------------------------------------------------------------------

namespace DateUtils
{
    bool isLeapYear(int year)
    {
        // Divisible by 4, except century years, unless divisible by 400.
        return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
    }

    int daysInMonth(int year, int month)
    {
        const int DAYS[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
        if (month < 1 || month > 12)
        {
            return 0;
        }
        if (month == 2 && isLeapYear(year))
        {
            return 29;
        }
        return DAYS[month - 1];
    }

    bool parseDateTime(const std::string& text, DateTime& result)
    {
        std::istringstream in(StringUtils::trim(text));

        // --- Date part: YYYY-MM-DD ---
        int year = 0, month = 0, day = 0;
        char dash1 = ' ', dash2 = ' ';
        if (!(in >> year >> dash1 >> month >> dash2 >> day))
        {
            return false;  // missing numbers or wrong shape
        }
        if (dash1 != '-' || dash2 != '-')
        {
            return false;
        }

        // --- Optional time part: HH:MM ---
        int hour = 23, minute = 59;   // default when no time is given
        std::string rest;
        std::getline(in, rest);       // everything after the date
        rest = StringUtils::trim(rest);
        if (!rest.empty())
        {
            std::istringstream timeIn(rest);
            char colon = ' ';
            std::string extra;
            if (!(timeIn >> hour >> colon >> minute) || colon != ':')
            {
                return false;
            }
            if (timeIn >> extra)
            {
                return false;  // leftover junk, e.g. "23:59 pm"
            }
        }

        // --- Range checks ---
        if (year < 2000 || year > 2099) return false;
        if (month < 1 || month > 12) return false;
        if (day < 1 || day > daysInMonth(year, month)) return false;
        if (hour < 0 || hour > 23) return false;
        if (minute < 0 || minute > 59) return false;

        // Only change 'result' once we know everything is valid.
        result.year = year;
        result.month = month;
        result.day = day;
        result.hour = hour;
        result.minute = minute;
        return true;
    }

    DateTime now()
    {
        std::time_t seconds = std::time(nullptr);       // seconds since 1970
        std::tm* local = std::localtime(&seconds);      // split into fields

        DateTime dt;
        dt.year = local->tm_year + 1900;  // tm_year counts from 1900
        dt.month = local->tm_mon + 1;     // tm_mon is 0-11
        dt.day = local->tm_mday;
        dt.hour = local->tm_hour;
        dt.minute = local->tm_min;
        return dt;
    }

    int compare(const DateTime& a, const DateTime& b)
    {
        // Compare the biggest unit first; only look at the next unit if tied.
        if (a.year != b.year)     return a.year - b.year;
        if (a.month != b.month)   return a.month - b.month;
        if (a.day != b.day)       return a.day - b.day;
        if (a.hour != b.hour)     return a.hour - b.hour;
        return a.minute - b.minute;
    }

    int daysUntil(const DateTime& from, const DateTime& to)
    {
        return dayNumber(to) - dayNumber(from);
    }

    std::string formatForDisplay(const DateTime& dt)
    {
        const std::string WEEKDAYS[7] = {"Sun", "Mon", "Tue", "Wed",
                                         "Thu", "Fri", "Sat"};
        const std::string MONTHS[12] = {"Jan", "Feb", "Mar", "Apr",
                                        "May", "Jun", "Jul", "Aug",
                                        "Sep", "Oct", "Nov", "Dec"};

        // Jan 1, 2000 (day 0) was a Saturday (index 6).
        int weekday = (dayNumber(dt) + 6) % 7;

        // Convert 24-hour time to 12-hour time with AM/PM.
        int hour12 = dt.hour % 12;
        if (hour12 == 0)
        {
            hour12 = 12;  // midnight and noon show as 12
        }
        std::string amPm = (dt.hour < 12) ? "AM" : "PM";

        std::ostringstream out;
        out << WEEKDAYS[weekday] << " " << MONTHS[dt.month - 1] << " "
            << twoDigits(dt.day) << " " << dt.year << ", "
            << hour12 << ":" << twoDigits(dt.minute) << " " << amPm;
        return out.str();
    }

    std::string formatForFile(const DateTime& dt)
    {
        std::ostringstream out;
        out << dt.year << "-" << twoDigits(dt.month) << "-" << twoDigits(dt.day)
            << " " << twoDigits(dt.hour) << ":" << twoDigits(dt.minute);
        return out.str();
    }
}
