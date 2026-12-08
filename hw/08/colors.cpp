// Homework 8: write the six functions from colors.h here.
//
// Every function first checks its precondition with assert.
// Delete the (void) lines once the function uses its parameters.
#include "colors.h"

#include <cassert>

unsigned int pack(unsigned int r, unsigned int g, unsigned int b) {
    // TODO
    (void)r;
    (void)g;
    (void)b;
    return 0;
}

void unpack(unsigned int color, unsigned int *r, unsigned int *g, unsigned int *b) {
    // TODO
    (void)color;
    (void)r;
    (void)g;
    (void)b;
}

unsigned int invert(unsigned int color) {
    // TODO
    (void)color;
    return 0;
}

unsigned int gray(unsigned int color) {
    // TODO: use unpack and pack.
    (void)color;
    return 0;
}

void swap_rb(unsigned int *color) {
    // TODO
    (void)color;
}

int count_bits(unsigned int x) {
    // TODO: a loop with & 1u and a shift.
    (void)x;
    return 0;
}
