// Homework.cpp

#include "Homework.h"

Homework::Homework(const std::string& title, const std::string& courseName,
                   const DateTime& dueDate)
    : Assignment(title, courseName, dueDate)  // let the base class store the shared data
{
}

std::string Homework::getTypeName() const
{
    return "Homework";
}

int Homework::getReminderDays() const
{
    return 7;
}

int Homework::getPriority(const DateTime& now) const
{
    // Homework is the baseline: just "how soon is it due?"
    return baseUrgency(now);
}

std::string Homework::getReminderText(const DateTime& now) const
{
    if (isPastDue(now))
    {
        return "Was due " + overduePhrase(now) +
               " - submit it ASAP and check the late policy.";
    }

    int days = daysLeft(now);
    if (days == 0)
    {
        return "Due today - finish it up and submit!";
    }
    if (days == 1)
    {
        return "Due tomorrow - make sure you've started.";
    }
    return "Due in " + daysPhrase(days) + " - block out time to work on it.";
}
