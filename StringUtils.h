// StringUtils.h
// Small text helpers shared by several files (trimming, lowercase,
// splitting a line on a separator character).

#ifndef STRINGUTILS_H
#define STRINGUTILS_H

#include <string>
#include <vector>

namespace StringUtils
{
    // Removes spaces, tabs, and newline characters ('\r', '\n') from both
    // ends. Example: "  CSCI 103 \r" -> "CSCI 103"
    std::string trim(const std::string& text);

    // Returns a lowercase copy. Example: "Exam" -> "exam"
    std::string toLower(const std::string& text);

    // True if a and b are the same ignoring upper/lower case.
    // Example: equalsIgnoreCase("csci 103", "CSCI 103") -> true
    bool equalsIgnoreCase(const std::string& a, const std::string& b);

    // Splits 'line' every time 'separator' appears.
    // Example: split("A|B||C", '|') -> {"A", "B", "", "C"}
    std::vector<std::string> split(const std::string& line, char separator);
}

#endif
