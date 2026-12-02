// Assignment.h
// Abstract base class for every kind of assignment.
//
// Anything that is the SAME for all assignments (title, course, due date,
// status, and the logic for "is it past due?") lives here.
// Anything that DIFFERS by type (priority, reminder window, reminder text)
// is a pure virtual function that each derived class overrides.
//
// Because of the pure virtual functions, Assignment is ABSTRACT: you can
// never create a plain "Assignment" object, only a Homework, Quiz, Exam,
// or Project. But you CAN hold any of them in an Assignment* pointer.

#ifndef ASSIGNMENT_H
#define ASSIGNMENT_H

#include <string>
#include <iostream>
#include "DateUtils.h"
#include "Status.h"

class Assignment
{
public:
    // New assignments start as Status::NotStarted.
    Assignment(const std::string& title, const std::string& courseName,
               const DateTime& dueDate);

    // Virtual destructor: needed because we delete derived objects
    // through Assignment* pointers (in Course's destructor).
    // Without 'virtual', the derived class's destructor would not run.
    virtual ~Assignment();

    // ----- Pure virtual functions (every derived class MUST override) -----

    // The type's name, e.g. "Exam". Also written to the save file so we
    // know which derived class to create when loading.
    virtual std::string getTypeName() const = 0;

    // How many days before the due date reminders should start.
    // Exam = 14, Project = 21, Homework = 7, Quiz = 3.
    virtual int getReminderDays() const = 0;

    // A number used to sort the reminder list (higher = more urgent).
    // Each type uses its own formula on top of baseUrgency().
    // Takes 'now' so the result changes as the due date gets closer.
    virtual int getPriority(const DateTime& now) const = 0;

    // A message that depends on the type and on how much time is left,
    // e.g. an Exam suggests a study plan, a Project lists milestones.
    virtual std::string getReminderText(const DateTime& now) const = 0;

    // ----- Shared (non-virtual) behavior, the same for every type -----

    // True if the due date/time has passed and the assignment is not complete.
    bool isPastDue(const DateTime& now) const;

    // True if the assignment is not complete, is not past due, and is due
    // within 'days' calendar days of now (0 = due today).
    bool isDueWithin(const DateTime& now, int days) const;

    // True if 'now' is inside this type's reminder window.
    // Calls the virtual getReminderDays(), so the window is 14 days for an
    // Exam but only 3 for a Quiz, even though this function is shared.
    bool shouldRemind(const DateTime& now) const;

    // Prints one formatted line (no newline at the end), e.g.
    //   [Exam]     Final Exam (CSCI 103) | due Mon Dec 14 2026, 8:00 AM | Not Started
    // Calls the virtual getTypeName(), so the right type name is printed.
    void print(std::ostream& out) const;

    // ----- Getters / setters -----
    std::string getTitle() const;
    std::string getCourseName() const;
    DateTime getDueDate() const;
    Status getStatus() const;
    void setStatus(Status newStatus);

protected:
    // Helpers for the derived classes.
    // 'protected' = derived classes can call these, outside code cannot.

    // Calendar days left until the due date (negative if the day has passed).
    int daysLeft(const DateTime& now) const;

    // Starting point for every getPriority() formula: the closer the due
    // date, the bigger the number. Due today = 100, 7 days out = 30,
    // 10 or more days out = 0. Past due keeps growing (3 days late = 130).
    int baseUrgency(const DateTime& now) const;

    // "1 day" or "3 days" (handles singular vs plural).
    static std::string daysPhrase(int days);

    // For overdue text: "earlier today", "1 day ago", or "4 days ago".
    std::string overduePhrase(const DateTime& now) const;

private:
    std::string title_;
    std::string courseName_;
    DateTime dueDate_;
    Status status_;
};

#endif
