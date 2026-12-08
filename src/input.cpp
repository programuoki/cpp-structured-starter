// input.cpp - the implementation of input.h. In topic 9 you write your own.
#include "input.h"

#include <cmath>
#include <cstdlib>
#include <iostream>
#include <stdexcept>
#include <string>

namespace {

// Shows the prompt at once, even when it doesn't end with a line break.
void ask(const std::string &prompt) {
    std::cout << prompt << std::flush;
}

// Tests run the program with INPUT_ECHO=1 and input from a file: then each
// line read is shown in the output, as the console shows what you type.
bool echo_input() {
    const char *echo = std::getenv("INPUT_ECHO");
    return echo != nullptr && std::string(echo) == "1";
}

// Reads one line without the line break (and without \r). When the input
// has ended there is nothing left to ask: the program stops.
std::string get_line() {
    std::string line;
    if (!std::getline(std::cin, line)) {
        std::cerr << "\nThe input ended.\n";
        std::exit(EXIT_FAILURE);
    }
    if (!line.empty() && line.back() == '\r') {
        line.pop_back();
    }
    if (echo_input()) {
        std::cout << line << '\n';
    }
    return line;
}

// Is there only blank space from position pos to the end of the line?
bool only_spaces(const std::string &line, std::size_t pos) {
    return line.find_first_not_of(" \t", pos) == std::string::npos;
}

} // namespace

int read_int(const std::string &prompt) {
    for (;;) {
        ask(prompt);
        std::string line = get_line();
        try {
            std::size_t used = 0;
            int value = std::stoi(line, &used);
            if (only_spaces(line, used)) {
                return value;
            }
        } catch (const std::exception &) {
            // not a number, or too big for an int: ask again
        }
        std::cout << "Not valid: enter a whole number.\n";
    }
}

double read_double(const std::string &prompt) {
    for (;;) {
        ask(prompt);
        std::string line = get_line();
        try {
            std::size_t used = 0;
            double value = std::stod(line, &used);
            if (only_spaces(line, used) && std::isfinite(value)) {
                return value;
            }
        } catch (const std::exception &) {
            // not a number, or out of range: ask again
        }
        std::cout << "Not valid: enter a number with a dot, e.g. 7.5.\n";
    }
}

std::string read_line(const std::string &prompt) {
    ask(prompt);
    return get_line();
}
