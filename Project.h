// Project.h
// A long-term project. Project "is-a" Assignment.
//   Reminder window: 21 days (projects are long, so start early)
//   Priority: base urgency + 15, with an extra +10 in the final 3 days
//   Reminder text: milestone checkpoints that change as the deadline nears

#ifndef PROJECT_H
#define PROJECT_H

#include <string>
#include "Assignment.h"

class Project : public Assignment
{
public:
    Project(const std::string& title, const std::string& courseName,
            const DateTime& dueDate);

    std::string getTypeName() const override;
    int getReminderDays() const override;
    int getPriority(const DateTime& now) const override;

    // Milestone-style text:
    //   15+ days left:  "Milestone 1: plan the design"
    //   8-14 days left: "Milestone 2: core features working"
    //   3-7 days left:  "Milestone 3: test and fix bugs"
    //   0-2 days left:  "Final stretch: polish and submit"
    std::string getReminderText(const DateTime& now) const override;
};

#endif
