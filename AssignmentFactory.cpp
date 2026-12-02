// AssignmentFactory.cpp

#include "AssignmentFactory.h"
#include "Homework.h"
#include "Quiz.h"
#include "Exam.h"
#include "Project.h"
#include "StringUtils.h"

Assignment* createAssignment(const std::string& typeName,
                             const std::string& title,
                             const std::string& courseName,
                             const DateTime& dueDate)
{
    // Each branch returns a pointer to a DERIVED object, stored as an
    // Assignment* (a base-class pointer). That is legal because a Homework
    // "is-a" Assignment, and it is what makes polymorphism possible later.
    if (StringUtils::equalsIgnoreCase(typeName, "Homework"))
    {
        return new Homework(title, courseName, dueDate);
    }
    if (StringUtils::equalsIgnoreCase(typeName, "Quiz"))
    {
        return new Quiz(title, courseName, dueDate);
    }
    if (StringUtils::equalsIgnoreCase(typeName, "Exam"))
    {
        return new Exam(title, courseName, dueDate);
    }
    if (StringUtils::equalsIgnoreCase(typeName, "Project"))
    {
        return new Project(title, courseName, dueDate);
    }
    return nullptr;  // unknown type
}

std::vector<std::string> getAssignmentTypeNames()
{
    std::vector<std::string> names;
    names.push_back("Homework");
    names.push_back("Quiz");
    names.push_back("Exam");
    names.push_back("Project");
    return names;
}
