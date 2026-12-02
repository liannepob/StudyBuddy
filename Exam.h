// Exam.h
// A midterm or final exam. Exam "is-a" Assignment.
//   Reminder window: 14 days (exams need the most preparation)
//   Priority: base urgency + 25 (highest of all types), so an exam two days
//             away ranks above homework due today
//   Reminder text: a study plan that changes as the exam gets closer

#ifndef EXAM_H
#define EXAM_H

#include <string>
#include "Assignment.h"

class Exam : public Assignment
{
public:
    Exam(const std::string& title, const std::string& courseName,
         const DateTime& dueDate);

    std::string getTypeName() const override;
    int getReminderDays() const override;
    int getPriority(const DateTime& now) const override;
    std::string getReminderText(const DateTime& now) const override;
};

#endif
