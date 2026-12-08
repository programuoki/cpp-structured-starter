// Homework 9: your own input.h implementation with std::getline, std::stoi
// and std::stod (topic 9's safe_input.cpp is a good starting point).
//
// Requirements:
// - the prompt shows at once (std::flush), even when it doesn't end with \n;
// - a number is read as a whole line and turned into a number with
//   std::stoi / std::stod; their exceptions are caught (try/catch), and junk
//   after the number is refused too;
// - when INPUT_ECHO=1, every line read is shown in the output, as the
//   console shows it (the tests need this);
// - when the input ends, write "The input ended." to std::cerr and end the
//   program with std::exit(EXIT_FAILURE).
//
// Delete the (void) lines once the function uses its parameters.
#include "input.h"

int read_int(const std::string &prompt) {
    // TODO
    (void)prompt;
    return 0;
}

double read_double(const std::string &prompt) {
    // TODO
    (void)prompt;
    return 0.0;
}

std::string read_line(const std::string &prompt) {
    // TODO
    (void)prompt;
    return "";
}
