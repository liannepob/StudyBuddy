// DateUtils.h
// Helper functions for working with due dates.
// Uses only <ctime> from the standard library (no external libraries).

#ifndef DATEUTILS_H
#define DATEUTILS_H

#include <string>

// A simple calendar date + time (24-hour clock, local time).
struct DateTime
{
    int year;
    int month;   // 1-12
    int day;     // 1-31
    int hour;    // 0-23
    int minute;  // 0-59
};

// All date helpers live in this namespace, so calls read like
// DateUtils::now() and it is clear where they come from.
namespace DateUtils
{
    // Parses text in the form "YYYY-MM-DD HH:MM" (e.g. "2026-12-05 23:59").
    // A date with no time ("2026-12-05") is allowed and means 23:59.
    // Checks that the date really exists (no Feb 30, no month 13, etc.).
    // Years 2000-2099 are accepted.
    // Returns true and fills 'result' on success, or false if the text is invalid.
    bool parseDateTime(const std::string& text, DateTime& result);

    // Returns the current local date and time.
    DateTime now();

    // Compares two dates.
    // Returns a negative number if a is before b, 0 if they are equal,
    // and a positive number if a is after b.
    int compare(const DateTime& a, const DateTime& b);

    // Number of calendar days from 'from' until 'to' (the time of day is
    // ignored). Negative if 'to' is on an earlier day.
    // Examples: Mon 11pm -> Tue 8am = 1 ("due tomorrow"),
    //           Mon 9am  -> Mon 11pm = 0 ("due today").
    int daysUntil(const DateTime& from, const DateTime& to);

    // Formats a date for the screen, e.g. "Sat Dec 05 2026, 11:59 PM".
    std::string formatForDisplay(const DateTime& dt);

    // Formats a date for the save file, e.g. "2026-12-05 23:59".
    // parseDateTime() can read this format back in.
    std::string formatForFile(const DateTime& dt);

    // True if 'year' is a leap year.
    bool isLeapYear(int year);

    // Number of days in the given month (handles leap years).
    int daysInMonth(int year, int month);
}

#endif
