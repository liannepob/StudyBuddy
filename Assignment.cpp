// Assignment.cpp
// Shared behavior for all assignment types. The type-specific behavior
// (getTypeName, getReminderDays, getPriority, getReminderText) is in
// Homework.cpp, Quiz.cpp, Exam.cpp, and Project.cpp.

#include "Assignment.h"
#include <iomanip>

Assignment::Assignment(const std::string& title, const std::string& courseName,
                       const DateTime& dueDate)
    : title_(title), courseName_(courseName), dueDate_(dueDate),
      status_(Status::NotStarted)
{
}

Assignment::~Assignment()
{
    // Nothing to clean up here (no dynamic memory in this class), but the
    // destructor must exist and be virtual so derived destructors run.
}

// ---------------------------------------------------------------------------
// Shared behavior
// ---------------------------------------------------------------------------

bool Assignment::isPastDue(const DateTime& now) const
{
    return status_ != Status::Complete && DateUtils::compare(dueDate_, now) < 0;
}

bool Assignment::isDueWithin(const DateTime& now, int days) const
{
    if (status_ == Status::Complete)
    {
        return false;
    }
    if (DateUtils::compare(dueDate_, now) < 0)
    {
        return false;  // already past due, not "upcoming"
    }
    return daysLeft(now) <= days;
}

bool Assignment::shouldRemind(const DateTime& now) const
{
    // getReminderDays() is virtual: each type supplies its own window.
    return isDueWithin(now, getReminderDays());
}

void Assignment::print(std::ostream& out) const
{
    // getTypeName() is virtual, so this prints "[Exam]", "[Quiz]", etc.
    // std::left + setw pads the type so the columns line up.
    out << std::left << std::setw(11) << ("[" + getTypeName() + "]")
        << title_ << " (" << courseName_ << ")"
        << " | due " << DateUtils::formatForDisplay(dueDate_)
        << " | " << statusToString(status_);
}

// ---------------------------------------------------------------------------
// Protected helpers for derived classes
// ---------------------------------------------------------------------------

int Assignment::daysLeft(const DateTime& now) const
{
    return DateUtils::daysUntil(now, dueDate_);
}

int Assignment::baseUrgency(const DateTime& now) const
{
    int urgency = 100 - 10 * daysLeft(now);
    if (urgency < 0)
    {
        urgency = 0;  // 10+ days away: not urgent yet (never negative)
    }
    return urgency;
}

std::string Assignment::daysPhrase(int days)
{
    if (days == 1)
    {
        return "1 day";
    }
    return std::to_string(days) + " days";
}

std::string Assignment::overduePhrase(const DateTime& now) const
{
    int daysAgo = -daysLeft(now);
    if (daysAgo <= 0)
    {
        return "earlier today";
    }
    return daysPhrase(daysAgo) + " ago";
}

// ---------------------------------------------------------------------------
// Getters / setters
// ---------------------------------------------------------------------------

std::string Assignment::getTitle() const
{
    return title_;
}

std::string Assignment::getCourseName() const
{
    return courseName_;
}

DateTime Assignment::getDueDate() const
{
    return dueDate_;
}

Status Assignment::getStatus() const
{
    return status_;
}

void Assignment::setStatus(Status newStatus)
{
    status_ = newStatus;
}
