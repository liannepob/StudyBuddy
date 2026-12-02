// Project.cpp

#include "Project.h"

Project::Project(const std::string& title, const std::string& courseName,
                 const DateTime& dueDate)
    : Assignment(title, courseName, dueDate)
{
}

std::string Project::getTypeName() const
{
    return "Project";
}

int Project::getReminderDays() const
{
    return 21;
}

int Project::getPriority(const DateTime& now) const
{
    int priority = baseUrgency(now) + 15;
    if (daysLeft(now) <= 3)
    {
        priority += 10;  // final crunch
    }
    return priority;
}

std::string Project::getReminderText(const DateTime& now) const
{
    if (isPastDue(now))
    {
        return "Deadline passed " + overduePhrase(now) +
               " - talk to your instructor or TA about next steps.";
    }

    int days = daysLeft(now);
    std::string prefix = daysPhrase(days) + " left. ";
    if (days == 0)
    {
        return "Due today! Final check: does it compile, is the README done? Submit!";
    }
    if (days <= 2)
    {
        return prefix + "Final stretch: polish, write up docs, and submit early.";
    }
    if (days <= 7)
    {
        return prefix + "Milestone 3: everything built - now test and fix bugs.";
    }
    if (days <= 14)
    {
        return prefix + "Milestone 2: core features should be working.";
    }
    return prefix + "Milestone 1: plan the design and split up the work.";
}
