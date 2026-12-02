// Course.cpp

#include "Course.h"
#include <iomanip>

Course::Course(const std::string& name)
    : name_(name)
{
}

Course::~Course()
{
    // This Course owns its assignments, so it must delete them.
    // Each element is an Assignment* that really points to a Homework,
    // Quiz, Exam, or Project. Because ~Assignment() is virtual, 'delete'
    // runs the correct derived destructor for each one.
    for (size_t i = 0; i < assignments_.size(); i++)
    {
        delete assignments_[i];
    }
    assignments_.clear();
}

bool Course::addAssignment(Assignment* a)
{
    if (a == nullptr)
    {
        return false;
    }
    assignments_.push_back(a);
    return true;
}

int Course::numAssignments() const
{
    return static_cast<int>(assignments_.size());
}

Assignment* Course::getAssignment(int index)
{
    if (index < 0 || index >= numAssignments())
    {
        return nullptr;
    }
    return assignments_[index];
}

const std::vector<Assignment*>& Course::getAssignments() const
{
    return assignments_;
}

void Course::printAssignments(std::ostream& out) const
{
    out << name_ << " (" << assignments_.size()
        << (assignments_.size() == 1 ? " assignment)" : " assignments)") << "\n";

    if (assignments_.empty())
    {
        out << "    (no assignments yet)\n";
        return;
    }
    for (size_t i = 0; i < assignments_.size(); i++)
    {
        out << std::right << std::setw(5) << (i + 1) << ". ";
        assignments_[i]->print(out);
        out << "\n";
    }
}

std::string Course::getName() const
{
    return name_;
}
