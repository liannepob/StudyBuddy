// Course.h
// One class the student is taking (e.g. "CSCI 103") and all of its
// assignments. A Course OWNS its Assignment objects: it deletes them in
// its destructor.

#ifndef COURSE_H
#define COURSE_H

#include <string>
#include <vector>
#include <iostream>
#include "Assignment.h"

class Course
{
public:
    explicit Course(const std::string& name);

    // Deletes every Assignment* in assignments_.
    ~Course();

    // Copying is disabled. A copy would hold the same pointers, so both
    // copies would delete the same assignments (a double delete crash).
    Course(const Course& other) = delete;
    Course& operator=(const Course& other) = delete;

    // Takes ownership of 'a' (Course will delete it later).
    // Returns false and does NOT take ownership if 'a' is nullptr.
    bool addAssignment(Assignment* a);

    // Number of assignments in this course.
    int numAssignments() const;

    // Returns the assignment at 'index' (0-based), or nullptr if the
    // index is out of range. Non-const version so the caller can change
    // its status.
    Assignment* getAssignment(int index);

    // Read-only access to the whole list (used by Tracker for reports
    // and saving). Returned by const reference so the vector is not copied.
    const std::vector<Assignment*>& getAssignments() const;

    // Prints the course name and a numbered list of its assignments:
    //   CSCI 103
    //     1. [Homework] PA4 - due ... - Not Started
    //     2. [Exam] Final - due ... - In Progress
    // The numbers match the indexes the menu asks for (shown 1-based).
    void printAssignments(std::ostream& out) const;

    std::string getName() const;

private:
    std::string name_;
    std::vector<Assignment*> assignments_;
};

#endif
