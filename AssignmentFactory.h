// AssignmentFactory.h
// One place that knows how to turn a type name ("Exam") into the matching
// derived object (new Exam(...)). Both the menu and file loading use it,
// so adding a new assignment type only requires changes here.

#ifndef ASSIGNMENTFACTORY_H
#define ASSIGNMENTFACTORY_H

#include <string>
#include <vector>
#include "Assignment.h"
#include "DateUtils.h"

// Creates the right derived class from its type name
// ("Homework", "Quiz", "Exam", "Project"; any capitalization).
// Returns a new object that the caller must delete (normally the Course
// that receives it), or nullptr if the type name is not recognized.
Assignment* createAssignment(const std::string& typeName,
                             const std::string& title,
                             const std::string& courseName,
                             const DateTime& dueDate);

// The list of type names createAssignment() understands, in menu order.
std::vector<std::string> getAssignmentTypeNames();

#endif
