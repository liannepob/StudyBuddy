// Status.h
// The progress state of an assignment, plus helpers to convert it
// to and from text (used for printing and for the save file).

#ifndef STATUS_H
#define STATUS_H

#include <string>

// enum class keeps these names scoped: you write Status::Complete,
// not just Complete, so they can't clash with other names.
enum class Status
{
    NotStarted,
    InProgress,
    Complete
};

// Converts a Status to text, e.g. Status::InProgress -> "In Progress".
// Used when printing to the screen.
std::string statusToString(Status s);

// Converts a Status to a single-word token, e.g. "InProgress".
// Used when writing the save file (no spaces, so it is easy to read back).
std::string statusToToken(Status s);

// Converts text back into a Status. Accepts either form above
// ("In Progress" or "InProgress", any capitalization).
// Returns true on success and stores the answer in 'result';
// returns false (and leaves 'result' unchanged) if the text is not recognized.
bool stringToStatus(const std::string& text, Status& result);

#endif
