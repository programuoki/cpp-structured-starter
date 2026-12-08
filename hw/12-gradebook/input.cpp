// Homework 12: put your input.cpp from hw/11-gradebook here. Until then every
// function stops the program with an explanation.
//
// TODO: your own input.cpp.
#include "input.h"

#include <cstdlib>
#include <iostream>

namespace {

void not_moved() {
    std::cerr << "input.cpp: put your input.cpp from hw/11-gradebook here.\n";
    std::exit(EXIT_FAILURE);
}

} // namespace

int read_int(const std::string &prompt) {
    (void)prompt;
    not_moved();
    return 0;
}

double read_double(const std::string &prompt) {
    (void)prompt;
    not_moved();
    return 0.0;
}

std::string read_line(const std::string &prompt) {
    (void)prompt;
    not_moved();
    return "";
}
