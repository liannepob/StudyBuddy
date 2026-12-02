// Quiz.h
// A short quiz. Quiz "is-a" Assignment.
//   Reminder window: 3 days (quizzes are small, so a short heads-up)
//   Priority: base urgency + 5, with an extra +15 "cram" boost the day
//             before and the day of the quiz
//   Reminder text: quick review tips

#ifndef QUIZ_H
#define QUIZ_H

#include <string>
#include "Assignment.h"

class Quiz : public Assignment
{
public:
    Quiz(const std::string& title, const std::string& courseName,
         const DateTime& dueDate);

    std::string getTypeName() const override;
    int getReminderDays() const override;
    int getPriority(const DateTime& now) const override;
    std::string getReminderText(const DateTime& now) const override;
};

#endif
