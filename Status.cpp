// Status.cpp
// Converts the Status enum to and from text.

#include "Status.h"
#include "StringUtils.h"

std::string statusToString(Status s)
{
    switch (s)
    {
        case Status::NotStarted: return "Not Started";
        case Status::InProgress: return "In Progress";
        case Status::Complete:   return "Complete";
    }
    return "Unknown";  // not reachable, but keeps the compiler happy
}

std::string statusToToken(Status s)
{
    switch (s)
    {
        case Status::NotStarted: return "NotStarted";
        case Status::InProgress: return "InProgress";
        case Status::Complete:   return "Complete";
    }
    return "Unknown";
}

bool stringToStatus(const std::string& text, Status& result)
{
    // Normalize: lowercase and remove spaces, so "In Progress",
    // "inprogress", and "INPROGRESS" all become "inprogress".
    std::string lower = StringUtils::toLower(StringUtils::trim(text));
    std::string squashed;
    for (size_t i = 0; i < lower.size(); i++)
    {
        if (lower[i] != ' ')
        {
            squashed += lower[i];
        }
    }

    if (squashed == "notstarted")
    {
        result = Status::NotStarted;
        return true;
    }
    if (squashed == "inprogress")
    {
        result = Status::InProgress;
        return true;
    }
    if (squashed == "complete" || squashed == "completed")
    {
        result = Status::Complete;
        return true;
    }
    return false;  // unrecognized text; 'result' is left unchanged
}
