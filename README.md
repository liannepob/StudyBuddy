# Study Tracker

A terminal-based assignment tracker written in C++. Add your classes and their homework, quizzes, exams and projects. The program then tells you what's due this week, what's overdue, and what to do next. Each type of assignment gives its own advice.

Built as a portfolio project for **CSCI 103 (Introduction to Programming) at USC**. The focus is object-oriented design: **inheritance, polymorphism, and abstract classes**.

```
=== Due in the next 7 days (most urgent first) ===
   1. [Project]  Portfolio Project Demo (CSCI 103) | due Sat Dec 05 2026, 2:00 PM | In Progress
        Priority 75 | 4 days left. Milestone 3: everything built - now test and fix bugs.
   2. [Quiz]     Quiz 6: Inheritance (CSCI 103) | due Mon Dec 07 2026, 10:00 AM | Not Started
        Priority 45 | Quiz in 6 days.
   3. [Homework] Problem Set 11 (MATH 225) | due Tue Dec 08 2026, 11:59 PM | Not Started
        Priority 30 | Due in 7 days - block out time to work on it.

=== Heads up: coming later, but start preparing now ===
   1. [Exam]     Final Exam (MATH 225) | due Sat Dec 12 2026, 11:00 AM | Not Started
        Priority 25 | Exam in 11 days - make a study schedule and find practice exams.
```

## Features

- First-run setup: enter how many classes you're taking and their names
- Add assignments of four types (Homework, Quiz, Exam, Project) with a due date and time
- Mark each assignment Not Started, In Progress, or Complete
- **Upcoming:** everything due in the next 7 days, sorted by priority, with a reminder for each
- **Heads up:** exams and projects that are further away but whose reminder window has started
- **Past due:** unfinished work whose deadline has passed, oldest first
- Saves to a plain text file so your data is kept between runs
- Rejects bad input (letters where a number is expected, impossible dates like Feb 30, empty names) without crashing

## Build and run

You need `g++` (or `clang++`) with C++11 support and `make`. There are no external libraries.

```bash
make            # build ./study_tracker
make run        # run with your own data (tracker_data.txt)
make demo       # run with a copy of the sample data (sample_data.txt)
make test       # build and run the automated tests (98 checks)
make clean      # delete compiled files
```

You can also choose a data file yourself: `./study_tracker my_semester.txt`.

`make demo` copies `sample_data.txt` to `demo_data.txt` first, so the demo never changes the sample file. The sample dates are set for early December 2026. If you run it much later, everything will show as past due, so edit the dates in `sample_data.txt`.

### Checking for memory leaks

```bash
make asan && ./run_tests                         # AddressSanitizer build
valgrind --leak-check=full ./run_tests           # Linux / Codio
leaks --atExit -- ./run_tests                    # macOS
```

## Class hierarchy

```
                 Assignment  (abstract)
                 - title, course, due date, status
                 + getTypeName()      = 0
                 + getReminderDays()  = 0
                 + getPriority(now)   = 0
                 + getReminderText(now) = 0
                 + isPastDue(), isDueWithin(), shouldRemind(), print()
                        ▲
       ┌──────────────┬─┴────────────┬──────────────┐
   Homework         Quiz           Exam          Project

   Tracker ──owns many──▶ Course ──owns many──▶ Assignment*
```

| Class | Role |
|---|---|
| `Assignment` | Abstract base class. Stores what every assignment has and implements the shared logic (past due, due within N days, printing). Declares four pure virtual functions. |
| `Homework`, `Quiz`, `Exam`, `Project` | Concrete subclasses. Each overrides the virtual functions with its own behavior (table below). |
| `Course` | A class name plus a `std::vector<Assignment*>`. Owns its assignments and deletes them in its destructor. |
| `Tracker` | Holds all courses (`std::vector<Course*>`). Builds the upcoming, heads-up and past-due reports, and saves/loads the data file. |
| `DateUtils` | Helper functions: parse `YYYY-MM-DD HH:MM`, get the current time, compare dates, count days until due, format for display. |
| `Status` | `enum class Status { NotStarted, InProgress, Complete }` with conversions to and from strings. |
| `AssignmentFactory` | `createAssignment("Exam", ...)` returns a `new Exam(...)`. Used by both the menu and file loading. |
| `StringUtils` | Trimming, lowercase, and splitting a line on `|`. |

### How the four types differ

| Type | Reminder window | Priority formula | Reminder text |
|---|---|---|---|
| Homework | 7 days | urgency | Simple countdown ("Due tomorrow - make sure you've started") |
| Quiz | 3 days | urgency + 5, plus 15 more the day before | Quick review tips |
| Exam | 14 days | urgency + 25 (highest) | Study plan that changes: schedule, then one topic per day, then a practice exam |
| Project | 21 days | urgency + 15, plus 10 more in the final 3 days | Milestones: plan, then core features, then testing, then polish and submit |

*Urgency* is the same for every type: 100 if due today, minus 10 for each day further away (never below 0).

### Where polymorphism happens

- **`Tracker.cpp`, `printReportEntry()`:** the main example, marked with a `POLYMORPHISM` comment. It receives an `Assignment*` and calls `getPriority(now)` and `getReminderText(now)` without knowing the real type. C++ calls the Exam, Quiz, Homework or Project version at runtime.
- **`Tracker.cpp`, `sortByPriority()`:** sorts a mixed list using each object's own `getPriority()` formula.
- **`Assignment::shouldRemind()`:** a function written once in the base class that calls the virtual `getReminderDays()`. That gives a 14-day window for exams and a 3-day window for quizzes.
- **`Course::~Course()`:** deletes `Assignment*` pointers. Because the destructor is `virtual`, each derived object is destroyed correctly.

## Project files

```
main.cpp                     Menu loop and input validation
Assignment.h / .cpp          Abstract base class
Homework.h / .cpp            \
Quiz.h / .cpp                 | Derived classes
Exam.h / .cpp                 |
Project.h / .cpp             /
AssignmentFactory.h / .cpp   Type name -> new derived object
Course.h / .cpp              One class and its assignments
Tracker.h / .cpp             All courses, reports, save/load
DateUtils.h / .cpp           Date helpers
Status.h / .cpp              Status enum + string conversion
StringUtils.h / .cpp         Text helpers
tests.cpp                    Automated tests (make test)
sample_data.txt              Demo data
Makefile
```

### Data file format

Plain text, one record per line, fields separated by `|`. Lines starting with `#` are comments.

```
COURSE|CSCI 103
ASSIGNMENT|Homework|Lab 12 Writeup|2026-11-28 23:59|InProgress
ASSIGNMENT|Exam|Final Exam|2026-12-15 08:00|NotStarted
```

Each `ASSIGNMENT` belongs to the `COURSE` above it. When loading, a bad line is skipped with a warning and the rest of the file still loads.

## Design decisions

1. **`Assignment` is abstract (pure virtual functions).** A plain "assignment" with no type doesn't make sense, so the compiler stops anyone from creating one.
2. **`getPriority()` and `getReminderText()` take `now` as a parameter.** They don't read the clock themselves. Priority and advice depend on how much time is left, and passing the date in lets the tests use a fixed date so results never change.
3. **Added a fourth virtual function, `getReminderDays()`.** It stores each type's reminder window and is used by the shared `shouldRemind()` function. This is the "base class calls derived behavior" pattern.
4. **Shared logic stays in the base class.** `isPastDue()`, `isDueWithin()`, `print()`, and the `baseUrgency()` starting point are written once. Subclasses only override what is actually different.
5. **Ownership is explicit.** `Tracker` owns `Course*` objects and `Course` owns `Assignment*` objects. Each deletes what it owns in its destructor. Copying `Course` and `Tracker` is disabled (`= delete`), because a copy would hold the same pointers and both copies would delete them. That would be a double delete.
6. **A factory function creates assignments from a type name.** The save file stores `"Exam"`, and `createAssignment()` turns that back into a `new Exam(...)`. The menu uses it too, so adding a fifth type only touches the factory.
7. **"Days until due" counts calendar days**, not 24-hour periods. Something due tomorrow at 8 AM is "1 day" away even at 11 PM tonight, which is how people think about deadlines.
8. **Upcoming means "due within 7 calendar days and not yet past due."** Past due means "the due time has passed and the status isn't Complete." Completed work never appears in either list.
9. **Dates are entered as `YYYY-MM-DD HH:MM` (24-hour time).** The time is optional and defaults to 11:59 PM, the usual deadline. Impossible dates (Feb 29 in a non-leap year, April 31, hour 24) are rejected. Years 2000–2099 are accepted.
10. **All input is read a whole line at a time** with `getline` and then parsed. Typing `abc` where a number is expected can't leave `cin` in a failed state.
11. **If input ends unexpectedly (Ctrl-D), unsaved changes are saved automatically.** "Save and quit" only quits if the save worked. "Quit without saving" asks for confirmation when there are unsaved changes.
12. **Names can't contain `|`** because it separates fields in the save file. Names are also limited to 60 characters, and duplicate class names are rejected regardless of case.
13. **Sorting is a hand-written insertion sort** so it's easy to follow. With a few dozen assignments, speed doesn't matter.
14. **Simplifications:** you can't delete or rename assignments yet, and there are at most 10 classes. Everything uses local time with no time zones, and there's a single save file.

## Possible future work

- Delete or edit an assignment
- Filter reports by class
- Per-assignment notes or estimated hours
- A `Reading` or `Lab` type, which only needs a new subclass and one line in the factory

## Team workflow

Two people, one repo. Each class is its own `.h`/`.cpp` pair, so the work splits cleanly:

- **Person A:** `Assignment`, `Homework`, `Quiz`, `Exam`, `Project`, `AssignmentFactory`, `DateUtils`, `Status`
- **Person B:** `Course`, `Tracker`, `main.cpp`, `tests.cpp`

Workflow: create a branch per feature (`git switch -c feature/exam-reminders`) and make small commits. Run `make test` before opening a pull request, and have your teammate review it before merging into `main`. Treat the `.h` files as the contract between the two halves, and tell your teammate before you change one.

