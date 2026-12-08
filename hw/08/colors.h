/**
 * @file colors.h
 * @brief Homework 8: a color as one number 0xRRGGBB and bit operations on
 *        it. You don't need to change this file: write the functions in
 *        colors.cpp.
 */
#ifndef HW08_COLORS_H
#define HW08_COLORS_H

/** The largest value of one component (R, G or B). */
constexpr unsigned int MAX_COMPONENT = 255u;

/** The largest value of a packed color. */
constexpr unsigned int MAX_COLOR = 0xFFFFFFu;

/**
 * @brief Packs three components into one number 0xRRGGBB.
 * @param r red
 * @param g green
 * @param b blue
 * @pre r, g and b <= MAX_COMPONENT
 * @return (r << 16) | (g << 8) | b, e.g. 255, 128, 0 -> 0xFF8000.
 */
unsigned int pack(unsigned int r, unsigned int g, unsigned int b);

/**
 * @brief Splits a color into its three components and returns them through
 *        pointers.
 * @param color 0xRRGGBB
 * @param r red is written here
 * @param g green is written here
 * @param b blue is written here
 * @pre color <= MAX_COLOR, r, g and b not nullptr
 */
void unpack(unsigned int color, unsigned int *r, unsigned int *g, unsigned int *b);

/**
 * @brief The opposite color: each of the 24 bits flipped.
 * @param color 0xRRGGBB
 * @pre color <= MAX_COLOR
 * @return e.g. 0xFF8000 -> 0x007FFF.
 */
unsigned int invert(unsigned int color);

/**
 * @brief A gray of the same brightness: all three components equal to
 *        (r + g + b) / 3 (integer division).
 * @param color 0xRRGGBB
 * @pre color <= MAX_COLOR
 * @return e.g. 0xFF8000 -> 0x7F7F7F.
 */
unsigned int gray(unsigned int color);

/**
 * @brief Swaps the red and blue components in place.
 * @param color a pointer to the color that is changed
 * @pre color != nullptr, *color <= MAX_COLOR
 */
void swap_rb(unsigned int *color);

/**
 * @brief How many bits of x are 1.
 * @param x any number
 * @return 0 to 32, e.g. 0xFF8000 -> 9.
 */
int count_bits(unsigned int x);

#endif
