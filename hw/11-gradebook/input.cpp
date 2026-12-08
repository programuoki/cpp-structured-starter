// Homework 11: put your input.cpp from hw/10-gradebook here. Until then every
// function stops the program with an explanation.
//
// TODO: your own input.cpp.
#include "input.h"

#include <cstdlib>
#include <iostream>
#include <string>

namespace {

[[noreturn]] void not_moved() {
    std::cerr << "input.cpp: put your input.cpp from hw/10-gradebook here.\n";
    std::exit(EXIT_FAILURE);
}

} // namespace

int read_int(const std::string &prompt) {
    (void)prompt;
    not_moved();
}

double read_double(const std::string &prompt) {
    (void)prompt;
    not_moved();
}

std::string read_line(const std::string &prompt) {
    (void)prompt;
    not_moved();
}
