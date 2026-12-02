// Exam.cpp

#include "Exam.h"

Exam::Exam(const std::string& title, const std::string& courseName,
           const DateTime& dueDate)
    : Assignment(title, courseName, dueDate)
{
}

std::string Exam::getTypeName() const
{
    return "Exam";
}

int Exam::getReminderDays() const
{
    return 14;
}

int Exam::getPriority(const DateTime& now) const
{
    // Exams get the biggest bonus because they take days of studying.
    return baseUrgency(now) + 25;
}

std::string Exam::getReminderText(const DateTime& now) const
{
    if (isPastDue(now))
    {
        return "Exam was " + overduePhrase(now) +
               " - mark it Complete if you took it.";
    }

    int days = daysLeft(now);
    std::string countdown = "Exam in " + daysPhrase(days);
    if (days == 0)
    {
        return "Exam today - get some rest and eat breakfast. You've got this!";
    }
    if (days <= 3)
    {
        return countdown + " - take a full timed practice exam.";
    }
    if (days <= 7)
    {
        return countdown + " - review one topic per day and note what's hard.";
    }
    return countdown + " - make a study schedule and find practice exams.";
}
