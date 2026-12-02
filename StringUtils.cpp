// StringUtils.cpp
// Implementation of the small text helpers declared in StringUtils.h.

#include "StringUtils.h"
#include <cctype>

namespace StringUtils
{
    std::string trim(const std::string& text)
    {
        const std::string whitespace = " \t\r\n";

        size_t start = text.find_first_not_of(whitespace);
        if (start == std::string::npos)
        {
            return "";  // the string was all whitespace
        }
        size_t end = text.find_last_not_of(whitespace);
        return text.substr(start, end - start + 1);
    }

    std::string toLower(const std::string& text)
    {
        std::string result = text;
        for (size_t i = 0; i < result.size(); i++)
        {
            // Cast to unsigned char first: tolower() is undefined for
            // negative char values.
            result[i] = static_cast<char>(
                std::tolower(static_cast<unsigned char>(result[i])));
        }
        return result;
    }

    bool equalsIgnoreCase(const std::string& a, const std::string& b)
    {
        return toLower(a) == toLower(b);
    }

    std::vector<std::string> split(const std::string& line, char separator)
    {
        std::vector<std::string> pieces;
        std::string current;

        for (size_t i = 0; i < line.size(); i++)
        {
            if (line[i] == separator)
            {
                pieces.push_back(current);
                current = "";
            }
            else
            {
                current += line[i];
            }
        }
        pieces.push_back(current);  // the last piece (after the final separator)
        return pieces;
    }
}
