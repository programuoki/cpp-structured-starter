// Homework 9: your safe input module. Don't change the list of functions:
// gradebook.cpp, main.cpp and the test programs call them. Turn the comments
// into Doxygen, as in topic 7: the file and brief tags at the top, and for
// every function brief, param and return.
//
// TODO: Doxygen comments.
#ifndef INPUT_H
#define INPUT_H

#include <string>

// Shows prompt and reads a whole number. An unfit line is refused with
// "Not valid: enter a whole number." and asked again.
int read_int(const std::string &prompt);

// Like read_int, but a real number with a dot; the error message is
// "Not valid: enter a number with a dot, e.g. 7.5."
double read_double(const std::string &prompt);

// Shows prompt and reads a whole line, without the line break.
std::string read_line(const std::string &prompt);

#endif
