// Tracker.h
// The top-level object: holds every Course for the semester and produces
// the reports (upcoming, past due, all). Also saves/loads the data file.
//
// This is where polymorphism is used: the report functions loop over
// Assignment* pointers and call getPriority() / getReminderText() without
// knowing whether each one is a Homework, Quiz, Exam, or Project.

#ifndef TRACKER_H
#define TRACKER_H

#include <string>
#include <vector>
#include <iostream>
#include "Course.h"
#include "Assignment.h"
#include "DateUtils.h"

class Tracker
{
public:
    Tracker();

    // Deletes every Course* in courses_ (each Course then deletes its
    // own assignments).
    ~Tracker();

    // Copying is disabled for the same reason as in Course: two copies
    // would both try to delete the same Course objects.
    Tracker(const Tracker& other) = delete;
    Tracker& operator=(const Tracker& other) = delete;

    // ----- Courses -----

    // Adds a new, empty course. Returns false if the name is empty or a
    // course with that name already exists (case-insensitive).
    bool addCourse(const std::string& name);

    int numCourses() const;

    // Total number of assignments across all courses.
    int numAssignments() const;

    // Returns the course at 'index' (0-based), or nullptr if out of range.
    Course* getCourse(int index);

    // Returns the course with this name (case-insensitive), or nullptr.
    Course* findCourse(const std::string& name);

    // Prints a numbered list of course names (for the menu to choose from).
    void printCourseList(std::ostream& out) const;

    // ----- Reports -----

    // How many assignments are due within 'days' days / are past due.
    // Used for the summary line at startup.
    int countUpcoming(const DateTime& now, int days) const;
    int countPastDue(const DateTime& now) const;

    // Assignments that are not complete and are due within 'days' days
    // (default 7), sorted by getPriority(), most urgent first.
    // Prints each one followed by its type-specific getReminderText().
    void printUpcoming(std::ostream& out, const DateTime& now,
                       int days = 7) const;

    // Early heads-up: assignments beyond the 'days'-day list whose OWN
    // reminder window has started (e.g. an Exam 12 days away, since exams
    // remind 14 days out). Uses the virtual getReminderDays().
    void printEarlyReminders(std::ostream& out, const DateTime& now,
                             int days = 7) const;

    // Assignments whose due date has passed and are not complete,
    // oldest first.
    void printPastDue(std::ostream& out, const DateTime& now) const;

    // Every assignment, grouped by course.
    void printAll(std::ostream& out) const;

    // ----- File save / load -----
    //
    // File format (one record per line, fields separated by '|'):
    //   COURSE|CSCI 103
    //   ASSIGNMENT|Homework|PA4|2026-12-05 23:59|InProgress
    //   ASSIGNMENT|Exam|Final|2026-12-12 08:00|NotStarted
    //   COURSE|MATH 225
    //   ...
    // Each ASSIGNMENT line belongs to the most recent COURSE line above it.
    // Blank lines and lines starting with '#' are ignored.
    // (The menu rejects titles/course names that contain '|'.)

    // Writes everything to 'filename'. Returns false if the file
    // could not be written.
    bool saveToFile(const std::string& filename) const;

    // Replaces the current data with the contents of 'filename'.
    // Returns false (and keeps the current data) if the file could not be
    // opened, e.g. on the first run. Bad lines are skipped with a warning
    // on std::cerr instead of crashing; 'skippedLines' gets the count.
    bool loadFromFile(const std::string& filename, int& skippedLines);

private:
    // Collects every assignment from every course into one list.
    // The pointers are borrowed, not owned: nothing in the returned
    // vector should be deleted.
    std::vector<Assignment*> getAllAssignments() const;

    // Deletes all courses (used before loading a file).
    void clear();

    std::vector<Course*> courses_;
};

#endif
