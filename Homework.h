// Homework.h
// A regular homework assignment. Homework "is-a" Assignment.
//   Reminder window: 7 days
//   Priority: base urgency only (the "normal" assignment, no bonus)
//   Reminder text: a simple countdown

#ifndef HOMEWORK_H
#define HOMEWORK_H

#include <string>
#include "Assignment.h"

class Homework : public Assignment
{
public:
    Homework(const std::string& title, const std::string& courseName,
             const DateTime& dueDate);

    // 'override' asks the compiler to check that these really replace
    // virtual functions from Assignment (it catches typos in the signature).
    std::string getTypeName() const override;
    int getReminderDays() const override;
    int getPriority(const DateTime& now) const override;
    std::string getReminderText(const DateTime& now) const override;
};

#endif
