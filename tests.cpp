// tests.cpp
// Automated tests for the Study Tracker classes. Run with:  make test
//
// Every test uses a FIXED "now" date (instead of the real clock) so the
// results are the same no matter what day you run them.

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <cstdio>   // std::remove (delete a file)
#include "DateUtils.h"
#include "Status.h"
#include "StringUtils.h"
#include "Assignment.h"
#include "Homework.h"
#include "Quiz.h"
#include "Exam.h"
#include "Project.h"
#include "AssignmentFactory.h"
#include "Course.h"
#include "Tracker.h"

int testsRun = 0;
int testsFailed = 0;

// Records one test result and prints a message if it failed.
void check(bool condition, const std::string& description)
{
    testsRun++;
    if (!condition)
    {
        testsFailed++;
        std::cout << "  FAILED: " << description << "\n";
    }
}

// Shortcut for making a DateTime in a test.
DateTime makeDate(int year, int month, int day, int hour, int minute)
{
    DateTime dt;
    dt.year = year;
    dt.month = month;
    dt.day = day;
    dt.hour = hour;
    dt.minute = minute;
    return dt;
}

void testStringUtils()
{
    std::cout << "StringUtils...\n";
    check(StringUtils::trim("  hi there \r\n") == "hi there", "trim both ends");
    check(StringUtils::trim("   ") == "", "trim all spaces");
    check(StringUtils::equalsIgnoreCase("CSCI 103", "csci 103"), "equalsIgnoreCase");
    std::vector<std::string> parts = StringUtils::split("A|B||C", '|');
    check(parts.size() == 4 && parts[2] == "" && parts[3] == "C", "split keeps empty fields");
}

void testStatus()
{
    std::cout << "Status...\n";
    Status s = Status::NotStarted;
    check(stringToStatus("In Progress", s) && s == Status::InProgress, "parse 'In Progress'");
    check(stringToStatus("complete", s) && s == Status::Complete, "parse 'complete'");
    check(stringToStatus("NotStarted", s) && s == Status::NotStarted, "parse token");
    check(!stringToStatus("finished-ish", s), "reject unknown status");
    check(statusToString(Status::InProgress) == "In Progress", "statusToString");
    check(statusToToken(Status::InProgress) == "InProgress", "statusToToken");
}

void testDateUtils()
{
    std::cout << "DateUtils...\n";
    DateTime d;

    check(DateUtils::parseDateTime("2026-12-05 14:30", d) &&
          d.year == 2026 && d.month == 12 && d.day == 5 &&
          d.hour == 14 && d.minute == 30, "parse full date and time");
    check(DateUtils::parseDateTime("2026-12-05", d) && d.hour == 23 && d.minute == 59,
          "date without time defaults to 23:59");
    check(DateUtils::parseDateTime("2028-02-29", d), "Feb 29 in a leap year");

    // Invalid input must be rejected, not crash.
    check(!DateUtils::parseDateTime("2027-02-29", d), "reject Feb 29 in non-leap year");
    check(!DateUtils::parseDateTime("2026-13-01", d), "reject month 13");
    check(!DateUtils::parseDateTime("2026-04-31", d), "reject April 31");
    check(!DateUtils::parseDateTime("2026-12-05 24:00", d), "reject hour 24");
    check(!DateUtils::parseDateTime("2026-12-05 9:60", d), "reject minute 60");
    check(!DateUtils::parseDateTime("12/05/2026", d), "reject wrong format");
    check(!DateUtils::parseDateTime("2026-12-05 11:59 pm", d), "reject trailing junk");
    check(!DateUtils::parseDateTime("tomorrow", d), "reject words");
    check(!DateUtils::parseDateTime("", d), "reject empty string");

    DateTime a = makeDate(2026, 12, 1, 9, 0);
    DateTime b = makeDate(2026, 12, 1, 23, 59);
    check(DateUtils::compare(a, b) < 0, "compare: earlier < later");
    check(DateUtils::compare(b, a) > 0, "compare: later > earlier");
    check(DateUtils::compare(a, a) == 0, "compare: equal");

    check(DateUtils::daysUntil(a, b) == 0, "same day = 0 days");
    check(DateUtils::daysUntil(a, makeDate(2026, 12, 8, 0, 0)) == 7, "7 days later");
    check(DateUtils::daysUntil(makeDate(2026, 12, 30, 0, 0),
                               makeDate(2027, 1, 2, 0, 0)) == 3, "across new year");
    check(DateUtils::daysUntil(a, makeDate(2026, 11, 28, 0, 0)) == -3, "past = negative");

    check(DateUtils::formatForDisplay(makeDate(2026, 12, 5, 23, 59)) ==
          "Sat Dec 05 2026, 11:59 PM", "formatForDisplay (PM)");
    check(DateUtils::formatForDisplay(makeDate(2026, 12, 7, 0, 5)) ==
          "Mon Dec 07 2026, 12:05 AM", "formatForDisplay (midnight)");
    check(DateUtils::formatForFile(makeDate(2026, 1, 2, 3, 4)) == "2026-01-02 03:04",
          "formatForFile");
}

void testPolymorphism()
{
    std::cout << "Assignment types (polymorphism)...\n";
    DateTime now = makeDate(2026, 12, 1, 9, 0);
    DateTime inTwoDays = makeDate(2026, 12, 3, 23, 59);

    // A vector of BASE-class pointers holding four DIFFERENT derived types.
    std::vector<Assignment*> list;
    list.push_back(new Homework("HW", "CSCI 103", inTwoDays));
    list.push_back(new Quiz("Quiz", "CSCI 103", inTwoDays));
    list.push_back(new Exam("Exam", "CSCI 103", inTwoDays));
    list.push_back(new Project("Proj", "CSCI 103", inTwoDays));

    // Same function call on each pointer -> different answer per type.
    check(list[0]->getTypeName() == "Homework", "Homework type name");
    check(list[1]->getTypeName() == "Quiz", "Quiz type name");
    check(list[2]->getTypeName() == "Exam", "Exam type name");
    check(list[3]->getTypeName() == "Project", "Project type name");

    check(list[0]->getReminderDays() == 7, "Homework reminds 7 days out");
    check(list[1]->getReminderDays() == 3, "Quiz reminds 3 days out");
    check(list[2]->getReminderDays() == 14, "Exam reminds 14 days out");
    check(list[3]->getReminderDays() == 21, "Project reminds 21 days out");

    // Same due date, but each type computes a different priority.
    // 2 days left -> base urgency 80.
    check(list[0]->getPriority(now) == 80, "Homework priority = base");
    check(list[1]->getPriority(now) == 85, "Quiz priority = base + 5");
    check(list[2]->getPriority(now) == 105, "Exam priority = base + 25");
    check(list[3]->getPriority(now) == 105, "Project priority = base + 15 + 10 (final 3 days)");
    check(list[2]->getPriority(now) > list[0]->getPriority(now),
          "Exam outranks Homework with the same due date");

    // Each type has its own reminder text.
    for (size_t i = 0; i < list.size(); i++)
    {
        for (size_t j = i + 1; j < list.size(); j++)
        {
            check(list[i]->getReminderText(now) != list[j]->getReminderText(now),
                  "reminder text differs between " + list[i]->getTypeName() +
                  " and " + list[j]->getTypeName());
        }
    }

    // Reminder windows: 10 days out, only Exam and Project should remind.
    DateTime tenDaysOut = makeDate(2026, 12, 11, 12, 0);
    Homework hw("HW", "C", tenDaysOut);
    Exam ex("EX", "C", tenDaysOut);
    Project pr("PR", "C", tenDaysOut);
    Quiz qz("QZ", "C", tenDaysOut);
    check(!hw.shouldRemind(now), "Homework 10 days out: no reminder yet");
    check(!qz.shouldRemind(now), "Quiz 10 days out: no reminder yet");
    check(ex.shouldRemind(now), "Exam 10 days out: reminder");
    check(pr.shouldRemind(now), "Project 10 days out: reminder");

    // Project milestone text changes over time.
    check(pr.getReminderText(now).find("Milestone 2") != std::string::npos,
          "Project 10 days out shows Milestone 2");
    check(pr.getReminderText(makeDate(2026, 11, 15, 9, 0)).find("Milestone 1") !=
          std::string::npos, "Project 26 days out shows Milestone 1");

    // Deleting through a base pointer works thanks to the virtual destructor.
    for (size_t i = 0; i < list.size(); i++)
    {
        delete list[i];
    }
}

void testPastDueAndUpcoming()
{
    std::cout << "Past due / upcoming...\n";
    DateTime now = makeDate(2026, 12, 1, 12, 0);

    Homework late("Late", "C", makeDate(2026, 11, 28, 23, 59));
    Homework earlierToday("Morning", "C", makeDate(2026, 12, 1, 9, 0));
    Homework tonight("Tonight", "C", makeDate(2026, 12, 1, 23, 59));
    Homework nextWeek("Next week", "C", makeDate(2026, 12, 8, 23, 59));
    Homework farAway("Far", "C", makeDate(2026, 12, 20, 23, 59));

    check(late.isPastDue(now), "3 days ago is past due");
    check(earlierToday.isPastDue(now), "earlier today is past due");
    check(!tonight.isPastDue(now), "tonight is not past due");
    check(tonight.isDueWithin(now, 7), "tonight is upcoming");
    check(nextWeek.isDueWithin(now, 7), "7 days out is upcoming");
    check(!farAway.isDueWithin(now, 7), "19 days out is not upcoming");
    check(!late.isDueWithin(now, 7), "past due is not upcoming");
    check(late.getReminderText(now).find("3 days ago") != std::string::npos,
          "overdue text says how long ago");

    late.setStatus(Status::Complete);
    check(!late.isPastDue(now), "complete assignment is never past due");
    tonight.setStatus(Status::Complete);
    check(!tonight.isDueWithin(now, 7), "complete assignment is never upcoming");
}

void testFactory()
{
    std::cout << "AssignmentFactory...\n";
    DateTime due = makeDate(2026, 12, 5, 23, 59);
    Assignment* a = createAssignment("exam", "Final", "CSCI 103", due);
    check(a != nullptr && a->getTypeName() == "Exam", "create Exam (lowercase name)");
    delete a;
    check(createAssignment("Essay", "X", "Y", due) == nullptr, "unknown type -> nullptr");
    check(getAssignmentTypeNames().size() == 4, "four type names");
}

void testCourseAndTracker()
{
    std::cout << "Course and Tracker...\n";
    Tracker tracker;
    check(tracker.addCourse("CSCI 103"), "add course");
    check(!tracker.addCourse("csci 103"), "reject duplicate (case-insensitive)");
    check(!tracker.addCourse("   "), "reject empty name");
    check(tracker.addCourse("MATH 225"), "add second course");
    check(tracker.numCourses() == 2, "two courses");
    check(tracker.getCourse(5) == nullptr, "out-of-range course -> nullptr");

    Course* csci = tracker.findCourse("CSCI 103");
    check(csci != nullptr, "findCourse");
    check(!csci->addAssignment(nullptr), "reject nullptr assignment");
    csci->addAssignment(new Homework("PA5", "CSCI 103", makeDate(2026, 12, 3, 23, 59)));
    csci->addAssignment(new Exam("Final", "CSCI 103", makeDate(2026, 12, 14, 8, 0)));
    Course* math = tracker.findCourse("math 225");
    math->addAssignment(new Quiz("Quiz 9", "MATH 225", makeDate(2026, 11, 27, 10, 0)));
    math->getAssignment(0)->setStatus(Status::InProgress);
    check(csci->getAssignment(2) == nullptr, "out-of-range assignment -> nullptr");

    DateTime now = makeDate(2026, 12, 1, 9, 0);
    check(tracker.numAssignments() == 3, "3 assignments total");
    check(tracker.countUpcoming(now, 7) == 1, "1 upcoming in 7 days");
    check(tracker.countPastDue(now) == 1, "1 past due");

    // The upcoming report prints the Exam under "Heads up" (14-day window).
    std::ostringstream report;
    tracker.printUpcoming(report, now, 7);
    tracker.printEarlyReminders(report, now, 7);
    check(report.str().find("PA5") != std::string::npos, "report lists PA5");
    check(report.str().find("Heads up") != std::string::npos &&
          report.str().find("Final") != std::string::npos, "Exam appears as early reminder");

    // Save, then load into a brand-new Tracker and compare.
    const std::string file = "test_data.tmp";
    check(tracker.saveToFile(file), "save to file");

    Tracker loaded;
    int skipped = -1;
    check(loaded.loadFromFile(file, skipped), "load from file");
    check(skipped == 0, "no skipped lines");
    check(loaded.numCourses() == 2 && loaded.numAssignments() == 3, "same counts after load");
    Course* loadedMath = loaded.findCourse("MATH 225");
    check(loadedMath != nullptr && loadedMath->numAssignments() == 1, "MATH 225 reloaded");
    if (loadedMath != nullptr && loadedMath->numAssignments() == 1)
    {
        Assignment* q = loadedMath->getAssignment(0);
        check(q->getTypeName() == "Quiz", "type survives save/load");
        check(q->getTitle() == "Quiz 9", "title survives save/load");
        check(q->getStatus() == Status::InProgress, "status survives save/load");
        check(DateUtils::compare(q->getDueDate(), makeDate(2026, 11, 27, 10, 0)) == 0,
              "due date survives save/load");
    }
    std::remove(file.c_str());

    // A file with bad lines should load the good lines and skip the rest.
    {
        std::ofstream bad(file.c_str());
        bad << "# comment\n"
            << "ASSIGNMENT|Homework|Orphan|2026-12-01 10:00|NotStarted\n"  // no course yet
            << "COURSE|BIO 101\n"
            << "ASSIGNMENT|Homework|Good|2026-12-01 10:00|NotStarted\n"
            << "ASSIGNMENT|Essay|Bad type|2026-12-01 10:00|NotStarted\n"
            << "ASSIGNMENT|Quiz|Bad date|2026-02-30 10:00|NotStarted\n"
            << "ASSIGNMENT|Quiz|Bad status|2026-12-01 10:00|Sorta\n"
            << "ASSIGNMENT|Quiz|Too few fields\n"
            << "random garbage\n";
    }
    Tracker partial;
    std::cout << "  (the warnings below are expected)\n";
    check(partial.loadFromFile(file, skipped), "load file with bad lines");
    check(skipped == 6, "6 bad lines skipped");
    check(partial.numCourses() == 1 && partial.numAssignments() == 1, "good lines kept");
    std::remove(file.c_str());

    int unused = 0;
    check(!partial.loadFromFile("no_such_file.txt", unused), "missing file -> false");
    check(partial.numAssignments() == 1, "failed load keeps existing data");
}

int main()
{
    testStringUtils();
    testStatus();
    testDateUtils();
    testPolymorphism();
    testPastDueAndUpcoming();
    testFactory();
    testCourseAndTracker();

    std::cout << "\n" << (testsRun - testsFailed) << " / " << testsRun
              << " tests passed.\n";
    return (testsFailed == 0) ? 0 : 1;
}
