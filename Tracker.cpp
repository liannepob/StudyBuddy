// Tracker.cpp

#include "Tracker.h"
#include "AssignmentFactory.h"
#include "StringUtils.h"
#include <fstream>
#include <iomanip>

// ---------------------------------------------------------------------------
// Sorting helpers (static = private to this file)
// Both use insertion sort: walk left to right, and slide each item left
// until it is in the right spot.
// ---------------------------------------------------------------------------

// Sorts so the HIGHEST getPriority() comes first.
static void sortByPriority(std::vector<Assignment*>& list, const DateTime& now)
{
    for (size_t i = 1; i < list.size(); i++)
    {
        Assignment* current = list[i];
        int currentPriority = current->getPriority(now);  // virtual call
        size_t j = i;
        while (j > 0 && list[j - 1]->getPriority(now) < currentPriority)
        {
            list[j] = list[j - 1];
            j--;
        }
        list[j] = current;
    }
}

// Sorts so the EARLIEST due date comes first.
static void sortByDueDate(std::vector<Assignment*>& list)
{
    for (size_t i = 1; i < list.size(); i++)
    {
        Assignment* current = list[i];
        size_t j = i;
        while (j > 0 &&
               DateUtils::compare(list[j - 1]->getDueDate(), current->getDueDate()) > 0)
        {
            list[j] = list[j - 1];
            j--;
        }
        list[j] = current;
    }
}

// Prints a numbered report entry: the assignment line, then an indented
// line with its priority and reminder text.
static void printReportEntry(std::ostream& out, int number,
                             const Assignment* a, const DateTime& now)
{
    out << std::right << std::setw(4) << number << ". ";
    a->print(out);
    out << "\n";

    // ===================== POLYMORPHISM =====================
    // 'a' is an Assignment* - this code does NOT know if it points to a
    // Homework, Quiz, Exam, or Project. Because getPriority() and
    // getReminderText() are virtual, C++ looks at the real object at
    // runtime and calls THAT class's version. So an Exam prints a study
    // plan, a Project prints milestones, and a Quiz gets a "cram" boost,
    // all from this one line of code with no if/else on the type.
    // ========================================================
    out << "        Priority " << a->getPriority(now) << " | "
        << a->getReminderText(now) << "\n";
}

// ---------------------------------------------------------------------------
// Constructor / destructor
// ---------------------------------------------------------------------------

Tracker::Tracker()
{
}

Tracker::~Tracker()
{
    clear();
}

void Tracker::clear()
{
    for (size_t i = 0; i < courses_.size(); i++)
    {
        delete courses_[i];  // ~Course() deletes that course's assignments
    }
    courses_.clear();
}

// ---------------------------------------------------------------------------
// Courses
// ---------------------------------------------------------------------------

bool Tracker::addCourse(const std::string& name)
{
    std::string cleanName = StringUtils::trim(name);
    if (cleanName.empty() || findCourse(cleanName) != nullptr)
    {
        return false;
    }
    courses_.push_back(new Course(cleanName));
    return true;
}

int Tracker::numCourses() const
{
    return static_cast<int>(courses_.size());
}

int Tracker::numAssignments() const
{
    return static_cast<int>(getAllAssignments().size());
}

Course* Tracker::getCourse(int index)
{
    if (index < 0 || index >= numCourses())
    {
        return nullptr;
    }
    return courses_[index];
}

Course* Tracker::findCourse(const std::string& name)
{
    std::string cleanName = StringUtils::trim(name);
    for (size_t i = 0; i < courses_.size(); i++)
    {
        if (StringUtils::equalsIgnoreCase(courses_[i]->getName(), cleanName))
        {
            return courses_[i];
        }
    }
    return nullptr;
}

void Tracker::printCourseList(std::ostream& out) const
{
    for (size_t i = 0; i < courses_.size(); i++)
    {
        out << std::right << std::setw(4) << (i + 1) << ". "
            << courses_[i]->getName() << " ("
            << courses_[i]->numAssignments() << ")\n";
    }
}

std::vector<Assignment*> Tracker::getAllAssignments() const
{
    std::vector<Assignment*> all;
    for (size_t i = 0; i < courses_.size(); i++)
    {
        const std::vector<Assignment*>& list = courses_[i]->getAssignments();
        for (size_t j = 0; j < list.size(); j++)
        {
            all.push_back(list[j]);
        }
    }
    return all;
}

// ---------------------------------------------------------------------------
// Reports
// ---------------------------------------------------------------------------

int Tracker::countUpcoming(const DateTime& now, int days) const
{
    std::vector<Assignment*> all = getAllAssignments();
    int count = 0;
    for (size_t i = 0; i < all.size(); i++)
    {
        if (all[i]->isDueWithin(now, days))
        {
            count++;
        }
    }
    return count;
}

int Tracker::countPastDue(const DateTime& now) const
{
    std::vector<Assignment*> all = getAllAssignments();
    int count = 0;
    for (size_t i = 0; i < all.size(); i++)
    {
        if (all[i]->isPastDue(now))
        {
            count++;
        }
    }
    return count;
}

void Tracker::printUpcoming(std::ostream& out, const DateTime& now, int days) const
{
    // Step 1: keep only the assignments due in the next 'days' days.
    std::vector<Assignment*> all = getAllAssignments();
    std::vector<Assignment*> upcoming;
    for (size_t i = 0; i < all.size(); i++)
    {
        if (all[i]->isDueWithin(now, days))
        {
            upcoming.push_back(all[i]);
        }
    }

    // Step 2: most urgent first. sortByPriority() calls the virtual
    // getPriority(), so each type's own formula decides the order.
    sortByPriority(upcoming, now);

    // Step 3: print. printReportEntry() is where the polymorphic calls
    // to getPriority() and getReminderText() happen (see the comment there).
    out << "\n=== Due in the next " << days << " days (most urgent first) ===\n";
    if (upcoming.empty())
    {
        out << "  Nothing due in the next " << days << " days. Nice work!\n";
        return;
    }
    for (size_t i = 0; i < upcoming.size(); i++)
    {
        printReportEntry(out, static_cast<int>(i + 1), upcoming[i], now);
    }
}

void Tracker::printEarlyReminders(std::ostream& out, const DateTime& now, int days) const
{
    std::vector<Assignment*> all = getAllAssignments();
    std::vector<Assignment*> early;
    for (size_t i = 0; i < all.size(); i++)
    {
        // shouldRemind() uses the virtual getReminderDays(): an Exam 12 days
        // away passes (14-day window) but Homework 12 days away does not.
        if (all[i]->shouldRemind(now) && !all[i]->isDueWithin(now, days))
        {
            early.push_back(all[i]);
        }
    }
    if (early.empty())
    {
        return;  // nothing to say, so print nothing
    }

    sortByDueDate(early);
    out << "\n=== Heads up: coming later, but start preparing now ===\n";
    for (size_t i = 0; i < early.size(); i++)
    {
        printReportEntry(out, static_cast<int>(i + 1), early[i], now);
    }
}

void Tracker::printPastDue(std::ostream& out, const DateTime& now) const
{
    std::vector<Assignment*> all = getAllAssignments();
    std::vector<Assignment*> pastDue;
    for (size_t i = 0; i < all.size(); i++)
    {
        if (all[i]->isPastDue(now))
        {
            pastDue.push_back(all[i]);
        }
    }
    sortByDueDate(pastDue);

    out << "\n=== Past due (not complete) ===\n";
    if (pastDue.empty())
    {
        out << "  Nothing past due. You're all caught up!\n";
        return;
    }
    for (size_t i = 0; i < pastDue.size(); i++)
    {
        printReportEntry(out, static_cast<int>(i + 1), pastDue[i], now);
    }
}

void Tracker::printAll(std::ostream& out) const
{
    out << "\n=== All assignments ===\n";
    if (courses_.empty())
    {
        out << "  No classes yet.\n";
        return;
    }
    for (size_t i = 0; i < courses_.size(); i++)
    {
        out << "\n";
        courses_[i]->printAssignments(out);
    }
}

// ---------------------------------------------------------------------------
// File save / load
// ---------------------------------------------------------------------------

bool Tracker::saveToFile(const std::string& filename) const
{
    std::ofstream out(filename.c_str());
    if (!out)
    {
        return false;
    }

    out << "# Study Tracker data file\n";
    out << "# COURSE|name\n";
    out << "# ASSIGNMENT|type|title|YYYY-MM-DD HH:MM|status\n";

    for (size_t i = 0; i < courses_.size(); i++)
    {
        out << "COURSE|" << courses_[i]->getName() << "\n";

        const std::vector<Assignment*>& list = courses_[i]->getAssignments();
        for (size_t j = 0; j < list.size(); j++)
        {
            const Assignment* a = list[j];
            out << "ASSIGNMENT|" << a->getTypeName()   // virtual: "Exam", etc.
                << "|" << a->getTitle()
                << "|" << DateUtils::formatForFile(a->getDueDate())
                << "|" << statusToToken(a->getStatus()) << "\n";
        }
    }

    out.close();
    return !out.fail();
}

bool Tracker::loadFromFile(const std::string& filename, int& skippedLines)
{
    skippedLines = 0;
    std::ifstream in(filename.c_str());
    if (!in)
    {
        return false;  // file doesn't exist yet (first run) or can't be read
    }

    clear();  // replace whatever was loaded before

    Course* currentCourse = nullptr;
    std::string line;
    int lineNumber = 0;

    while (std::getline(in, line))
    {
        lineNumber++;
        line = StringUtils::trim(line);
        if (line.empty() || line[0] == '#')
        {
            continue;  // blank line or comment
        }

        std::vector<std::string> fields = StringUtils::split(line, '|');
        for (size_t i = 0; i < fields.size(); i++)
        {
            fields[i] = StringUtils::trim(fields[i]);
        }
        bool ok = false;

        if (fields[0] == "COURSE" && fields.size() == 2 && !fields[1].empty())
        {
            // A repeated course name reuses the existing course.
            addCourse(fields[1]);
            currentCourse = findCourse(fields[1]);
            ok = true;
        }
        else if (fields[0] == "ASSIGNMENT" && fields.size() == 5 &&
                 currentCourse != nullptr && !fields[2].empty())
        {
            DateTime due;
            Status status;
            if (DateUtils::parseDateTime(fields[3], due) &&
                stringToStatus(fields[4], status))
            {
                // The factory reads the type name and builds the matching
                // derived object (Homework, Quiz, Exam, or Project).
                Assignment* a = createAssignment(fields[1], fields[2],
                                                 currentCourse->getName(), due);
                if (a != nullptr)
                {
                    a->setStatus(status);
                    currentCourse->addAssignment(a);  // course now owns 'a'
                    ok = true;
                }
            }
        }

        if (!ok)
        {
            std::cerr << "Warning: skipping bad line " << lineNumber
                      << " in " << filename << ": " << line << "\n";
            skippedLines++;
        }
    }
    return true;
}
