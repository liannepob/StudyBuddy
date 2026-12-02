# Makefile for Study Tracker
#
#   make            build the program (./study_tracker)
#   make run        build and run with your own data (tracker_data.txt)
#   make demo       build and run with a copy of the sample data
#   make test       build and run the automated tests
#   make asan       rebuild everything with AddressSanitizer (memory checks)
#   make clean      delete compiled files

CXX      = g++
CXXFLAGS = -std=c++11 -Wall -Wextra -pedantic -g

TARGET      = study_tracker
TEST_TARGET = run_tests

# Every .cpp file except main.cpp and tests.cpp
LIB_OBJS = StringUtils.o Status.o DateUtils.o \
           Assignment.o Homework.o Quiz.o Exam.o Project.o AssignmentFactory.o \
           Course.o Tracker.o

HEADERS = $(wildcard *.h)

all: $(TARGET)

$(TARGET): main.o $(LIB_OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

$(TEST_TARGET): tests.o $(LIB_OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

# Compile any .cpp into a .o. Every object depends on all headers, so
# changing a header rebuilds everything (simple and always correct).
%.o: %.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

demo: $(TARGET)
	cp sample_data.txt demo_data.txt
	./$(TARGET) demo_data.txt

test: $(TEST_TARGET)
	./$(TEST_TARGET)

asan: clean
	$(MAKE) CXXFLAGS="$(CXXFLAGS) -fsanitize=address -fno-omit-frame-pointer" $(TARGET) $(TEST_TARGET)

clean:
	rm -f *.o $(TARGET) $(TEST_TARGET)
	rm -rf *.dSYM

.PHONY: all run demo test asan clean
