// Quiz.cpp

#include "Quiz.h"

Quiz::Quiz(const std::string& title, const std::string& courseName,
           const DateTime& dueDate)
    : Assignment(title, courseName, dueDate)
{
}

std::string Quiz::getTypeName() const
{
    return "Quiz";
}

int Quiz::getReminderDays() const
{
    return 3;
}

int Quiz::getPriority(const DateTime& now) const
{
    int priority = baseUrgency(now) + 5;
    if (daysLeft(now) <= 1)
    {
        priority += 15;  // cram time: quiz is today or tomorrow
    }
    return priority;
}

std::string Quiz::getReminderText(const DateTime& now) const
{
    if (isPastDue(now))
    {
        return "Quiz was " + overduePhrase(now) +
               " - mark it Complete if you took it, or ask about a makeup.";
    }

    int days = daysLeft(now);
    if (days == 0)
    {
        return "Quiz today! Skim your notes before class.";
    }
    if (days <= 3)
    {
        return "Quiz in " + daysPhrase(days) +
               " - review lecture slides and redo a few practice problems.";
    }
    return "Quiz in " + daysPhrase(days) + ".";
}
