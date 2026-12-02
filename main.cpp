// main.cpp
// Study Tracker: a terminal program for keeping track of assignments.
//
// Usage:  ./study_tracker [data_file]
//   data_file defaults to tracker_data.txt. It is loaded at startup (if it
//   exists) and written when you choose Save.
//
// main.cpp only handles talking to the user (menus and input checking).
// All the real work is done by the Tracker, Course, and Assignment classes.
//
// Every input helper returns false if input has ended (Ctrl-D or the end of
// a piped file), so the program can exit cleanly instead of looping forever.

#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include "Tracker.h"
#include "Course.h"
#include "Assignment.h"
#include "AssignmentFactory.h"
#include "DateUtils.h"
#include "Status.h"
#include "StringUtils.h"

const std::string DEFAULT_DATA_FILE = "tracker_data.txt";
const int MAX_NAME_LENGTH = 60;
const int MAX_CLASSES = 10;
const int UPCOMING_DAYS = 7;

// ---------------------------------------------------------------------------
// Input helpers
// ---------------------------------------------------------------------------

// Prints 'prompt', reads one whole line, and trims it.
// Returns false if there is no more input.
bool readLine(const std::string& prompt, std::string& result)
{
    std::cout << prompt;
    if (!std::getline(std::cin, result))
    {
        return false;
    }
    result = StringUtils::trim(result);
    return true;
}

// Keeps asking until the user types a whole number from minValue to maxValue.
// Reading a whole line first (instead of cin >> value) means bad input like
// "abc" or "3x" can't leave cin stuck in a failed state.
bool readInt(const std::string& prompt, int minValue, int maxValue, int& result)
{
    while (true)
    {
        std::string line;
        if (!readLine(prompt, line))
        {
            return false;
        }

        std::istringstream in(line);
        int value = 0;
        std::string extra;
        if ((in >> value) && !(in >> extra) &&
            value >= minValue && value <= maxValue)
        {
            result = value;
            return true;
        }
        std::cout << "  Please enter a whole number from " << minValue
                  << " to " << maxValue << ".\n";
    }
}

// Keeps asking until the user types a usable name: not empty, not too long,
// and without '|' (that character separates fields in the save file).
bool readName(const std::string& prompt, std::string& result)
{
    while (true)
    {
        if (!readLine(prompt, result))
        {
            return false;
        }
        if (result.empty())
        {
            std::cout << "  The name can't be empty.\n";
        }
        else if (result.find('|') != std::string::npos)
        {
            std::cout << "  Please don't use the '|' character.\n";
        }
        else if (static_cast<int>(result.size()) > MAX_NAME_LENGTH)
        {
            std::cout << "  Please keep it to " << MAX_NAME_LENGTH
                      << " characters or fewer.\n";
        }
        else
        {
            return true;
        }
    }
}

// Keeps asking until the user types a real date (see DateUtils::parseDateTime).
bool readDate(const std::string& prompt, DateTime& result)
{
    while (true)
    {
        std::string line;
        if (!readLine(prompt, line))
        {
            return false;
        }
        if (DateUtils::parseDateTime(line, result))
        {
            return true;
        }
        std::cout << "  That isn't a valid date. Use YYYY-MM-DD or "
                     "YYYY-MM-DD HH:MM (24-hour), e.g. 2026-12-05 or "
                     "2026-12-05 14:30.\n";
    }
}

// Keeps asking until the user answers y/yes or n/no.
bool readYesNo(const std::string& prompt, bool& answer)
{
    while (true)
    {
        std::string line;
        if (!readLine(prompt, line))
        {
            return false;
        }
        line = StringUtils::toLower(line);
        if (line == "y" || line == "yes")
        {
            answer = true;
            return true;
        }
        if (line == "n" || line == "no")
        {
            answer = false;
            return true;
        }
        std::cout << "  Please type y or n.\n";
    }
}

// ---------------------------------------------------------------------------
// Menu actions. Each returns false only if input has ended.
// ---------------------------------------------------------------------------

// Lets the user pick a class from a numbered list. Sets 'course' to nullptr
// (and returns true) if there are no classes yet.
bool chooseCourse(Tracker& tracker, Course*& course)
{
    course = nullptr;
    if (tracker.numCourses() == 0)
    {
        std::cout << "You don't have any classes yet. Add one first (option 1).\n";
        return true;
    }

    std::cout << "\nYour classes:\n";
    tracker.printCourseList(std::cout);
    int choice = 0;
    if (!readInt("Choose a class (1-" + std::to_string(tracker.numCourses()) + "): ",
                 1, tracker.numCourses(), choice))
    {
        return false;
    }
    course = tracker.getCourse(choice - 1);  // menu is 1-based, vector is 0-based
    return true;
}

// Asks for one class name (re-asking on duplicates) and adds it.
bool addOneClass(Tracker& tracker, const std::string& prompt)
{
    while (true)
    {
        std::string name;
        if (!readName(prompt, name))
        {
            return false;
        }
        if (tracker.addCourse(name))
        {
            return true;
        }
        std::cout << "  You already have a class called \"" << name << "\".\n";
    }
}

// First-run setup: how many classes, then the name of each.
bool setUpSemester(Tracker& tracker)
{
    std::cout << "\nLet's set up your semester.\n";
    int count = 0;
    if (!readInt("How many classes are you taking? (1-" +
                 std::to_string(MAX_CLASSES) + "): ", 1, MAX_CLASSES, count))
    {
        return false;
    }
    for (int i = 1; i <= count; i++)
    {
        if (!addOneClass(tracker, "  Name of class " + std::to_string(i) +
                                  " (e.g. CSCI 103): "))
        {
            return false;
        }
    }
    std::cout << "Great! Use option 2 to add assignments to your classes.\n";
    return true;
}

bool addClassMenu(Tracker& tracker, bool& changed)
{
    if (tracker.numCourses() >= MAX_CLASSES)
    {
        std::cout << "You already have " << MAX_CLASSES << " classes (the limit).\n";
        return true;
    }
    if (!addOneClass(tracker, "Class name (e.g. MATH 225): "))
    {
        return false;
    }
    std::cout << "Class added.\n";
    changed = true;
    return true;
}

bool addAssignmentMenu(Tracker& tracker, bool& changed)
{
    Course* course = nullptr;
    if (!chooseCourse(tracker, course))
    {
        return false;
    }
    if (course == nullptr)
    {
        return true;  // no classes yet; message already printed
    }

    // Pick the type. The list comes from the factory, so adding a new
    // type there automatically adds it to this menu.
    std::vector<std::string> types = getAssignmentTypeNames();
    std::cout << "\nAssignment type:\n";
    for (size_t i = 0; i < types.size(); i++)
    {
        std::cout << "  " << (i + 1) << ". " << types[i] << "\n";
    }
    int typeChoice = 0;
    if (!readInt("Choose a type (1-" + std::to_string(types.size()) + "): ",
                 1, static_cast<int>(types.size()), typeChoice))
    {
        return false;
    }

    std::string title;
    if (!readName("Title (e.g. PA5): ", title))
    {
        return false;
    }

    DateTime due;
    if (!readDate("Due date (YYYY-MM-DD, optional HH:MM; default 23:59): ", due))
    {
        return false;
    }

    // Adding something already past due is allowed (e.g. catching up on
    // old work), but double-check in case it was a typo.
    DateTime now = DateUtils::now();
    if (DateUtils::compare(due, now) < 0)
    {
        bool addAnyway = false;
        if (!readYesNo("That date is already in the past. Add it anyway? (y/n): ",
                       addAnyway))
        {
            return false;
        }
        if (!addAnyway)
        {
            std::cout << "Assignment not added.\n";
            return true;
        }
    }

    Assignment* a = createAssignment(types[typeChoice - 1], title,
                                     course->getName(), due);
    course->addAssignment(a);  // the Course now owns this object
    changed = true;

    std::cout << "Added: ";
    a->print(std::cout);
    // getReminderDays() is virtual, so this number depends on the type.
    std::cout << "\nReminders for this " << a->getTypeName() << " start "
              << a->getReminderDays() << " days before it's due.\n";
    return true;
}

bool updateStatusMenu(Tracker& tracker, bool& changed)
{
    Course* course = nullptr;
    if (!chooseCourse(tracker, course))
    {
        return false;
    }
    if (course == nullptr)
    {
        return true;
    }
    if (course->numAssignments() == 0)
    {
        std::cout << course->getName()
                  << " has no assignments yet. Add one first (option 2).\n";
        return true;
    }

    std::cout << "\n";
    course->printAssignments(std::cout);
    int choice = 0;
    if (!readInt("Choose an assignment (1-" +
                 std::to_string(course->numAssignments()) + "): ",
                 1, course->numAssignments(), choice))
    {
        return false;
    }
    Assignment* a = course->getAssignment(choice - 1);

    std::cout << "\nNew status:\n"
              << "  1. " << statusToString(Status::NotStarted) << "\n"
              << "  2. " << statusToString(Status::InProgress) << "\n"
              << "  3. " << statusToString(Status::Complete) << "\n";
    int statusChoice = 0;
    if (!readInt("Choose a status (1-3): ", 1, 3, statusChoice))
    {
        return false;
    }

    Status newStatus = Status::NotStarted;
    if (statusChoice == 2)
    {
        newStatus = Status::InProgress;
    }
    else if (statusChoice == 3)
    {
        newStatus = Status::Complete;
    }
    a->setStatus(newStatus);
    changed = true;

    std::cout << "Updated: ";
    a->print(std::cout);
    std::cout << "\n";
    return true;
}

bool save(const Tracker& tracker, const std::string& filename, bool& changed)
{
    if (tracker.saveToFile(filename))
    {
        std::cout << "Saved to " << filename << ".\n";
        changed = false;
        return true;
    }
    std::cout << "Error: could not write to " << filename << ".\n";
    return false;
}

// One-line overview, shown at startup.
void printSummary(const Tracker& tracker)
{
    DateTime now = DateUtils::now();
    std::cout << "\nToday is " << DateUtils::formatForDisplay(now) << ".\n"
              << "You have " << tracker.countUpcoming(now, UPCOMING_DAYS)
              << " assignment(s) due in the next " << UPCOMING_DAYS
              << " days and " << tracker.countPastDue(now)
              << " past due.\n";
}

void printMenu()
{
    std::cout << "\n========== Study Tracker ==========\n"
              << "  1. Add a class\n"
              << "  2. Add an assignment\n"
              << "  3. Update an assignment's status\n"
              << "  4. View upcoming (next " << UPCOMING_DAYS << " days)\n"
              << "  5. View past due\n"
              << "  6. View all assignments\n"
              << "  7. Save\n"
              << "  8. Save and quit\n"
              << "  9. Quit without saving\n"
              << "===================================\n";
}

// ---------------------------------------------------------------------------
// main
// ---------------------------------------------------------------------------

int main(int argc, char* argv[])
{
    if (argc > 2)
    {
        std::cerr << "Usage: " << argv[0] << " [data_file]\n";
        return 1;
    }
    std::string dataFile = (argc == 2) ? argv[1] : DEFAULT_DATA_FILE;

    // The Tracker is a local variable, so its destructor runs automatically
    // when main returns, which frees every Course and Assignment.
    Tracker tracker;
    bool changed = false;    // true if there are unsaved changes
    bool inputOpen = true;   // false once the user's input has ended

    std::cout << "Welcome to Study Tracker!\n";

    int skipped = 0;
    if (tracker.loadFromFile(dataFile, skipped))
    {
        std::cout << "Loaded " << tracker.numCourses() << " class(es) and "
                  << tracker.numAssignments() << " assignment(s) from "
                  << dataFile << ".\n";
        if (skipped > 0)
        {
            std::cout << "(" << skipped << " bad line(s) in the file were skipped.)\n";
        }
    }
    else
    {
        std::cout << "No saved data found in " << dataFile << ".\n";
    }

    if (tracker.numCourses() == 0)
    {
        inputOpen = setUpSemester(tracker);
        changed = true;
    }

    if (inputOpen)
    {
        printSummary(tracker);
    }

    bool quit = false;
    while (inputOpen && !quit)
    {
        printMenu();
        int choice = 0;
        if (!readInt("Choose an option (1-9): ", 1, 9, choice))
        {
            inputOpen = false;
            break;
        }

        DateTime now = DateUtils::now();
        switch (choice)
        {
            case 1:
                inputOpen = addClassMenu(tracker, changed);
                break;
            case 2:
                inputOpen = addAssignmentMenu(tracker, changed);
                break;
            case 3:
                inputOpen = updateStatusMenu(tracker, changed);
                break;
            case 4:
                tracker.printUpcoming(std::cout, now, UPCOMING_DAYS);
                tracker.printEarlyReminders(std::cout, now, UPCOMING_DAYS);
                break;
            case 5:
                tracker.printPastDue(std::cout, now);
                break;
            case 6:
                tracker.printAll(std::cout);
                break;
            case 7:
                save(tracker, dataFile, changed);
                break;
            case 8:
                // Only quit if the save worked, so data is never lost.
                quit = save(tracker, dataFile, changed);
                break;
            case 9:
                if (changed)
                {
                    bool reallyQuit = false;
                    inputOpen = readYesNo("You have unsaved changes. Quit anyway? (y/n): ",
                                          reallyQuit);
                    quit = reallyQuit;
                }
                else
                {
                    quit = true;
                }
                break;
        }
    }

    // If input ended unexpectedly (Ctrl-D), save so no work is lost.
    if (!inputOpen)
    {
        std::cout << "\nInput ended.\n";
        if (changed)
        {
            save(tracker, dataFile, changed);
        }
    }

    std::cout << "Goodbye!\n";
    return 0;
}
