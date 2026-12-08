// Homework 8: function tests. You don't need to change this file. When a
// test fails, assert prints which line was false.
#include <cassert>
#include <iostream>

#include "colors.h"

int main() {
    assert(pack(255, 128, 0) == 0xFF8000u);
    assert(pack(1, 2, 3) == 0x010203u);
    assert(pack(0, 0, 0) == 0u);

    unsigned int r = 999;
    unsigned int g = 999;
    unsigned int b = 999;
    unpack(0x123456u, &r, &g, &b);
    assert(r == 0x12u && g == 0x34u && b == 0x56u);
    unpack(0xFF8000u, &r, &g, &b);
    assert(r == 255u && g == 128u && b == 0u);

    assert(invert(0xFF8000u) == 0x007FFFu);
    assert(invert(0u) == 0xFFFFFFu);

    assert(gray(0xFF8000u) == 0x7F7F7Fu);
    assert(gray(0x123456u) == 0x343434u);

    unsigned int c = 0x123456u;
    swap_rb(&c);
    assert(c == 0x563412u);
    swap_rb(&c);
    assert(c == 0x123456u);

    assert(count_bits(0u) == 0);
    assert(count_bits(0xFFu) == 8);
    assert(count_bits(0xFF8000u) == 9);
    assert(count_bits(0xFFFFFFFFu) == 32);

    std::cout << "All function tests passed.\n";
    return 0;
}
