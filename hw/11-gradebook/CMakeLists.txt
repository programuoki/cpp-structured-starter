# Homework 11: The gradebook, version 5: a file. You don't need to change
# this file.

# Your input.cpp from hw/10-gradebook.
add_library(hw11_input STATIC input.cpp)
target_include_directories(hw11_input PUBLIC .)

add_library(hw11_gradebook_lib STATIC gradebook.cpp)
target_include_directories(hw11_gradebook_lib PUBLIC .)
target_link_libraries(hw11_gradebook_lib PUBLIC hw11_input)

add_executable(hw11_gradebook main.cpp)
target_link_libraries(hw11_gradebook PRIVATE hw11_gradebook_lib)

# Function tests.
course_unit_test(NAME hw11_functions
                 SOURCES unit_tests.cpp gradebook.cpp
                 LIBS hw11_input
                 LABEL hw11)

# save_students(..., -1) breaks the precondition: your assert must stop the program.
add_executable(hw11_precondition precondition.cpp gradebook.cpp)
target_compile_options(hw11_precondition PRIVATE -UNDEBUG)
target_link_libraries(hw11_precondition PRIVATE hw11_input)
course_stop_test(NAME hw11_precondition
                 TARGET hw11_precondition
                 MESSAGE "save_students(..., -1) must stop at an assert that checks the precondition n >= 0."
                 LABEL hw11)

# The whole program, each test in its own folder with its own gradebook.txt.
set(t ${CMAKE_CURRENT_SOURCE_DIR}/tests)
# 1: no file yet.
course_output_test(NAME hw11_gradebook_1
                   TARGET hw11_gradebook
                   INPUT ${t}/1.in.txt
                   EXPECTED ${t}/1.expected.txt
                   DATA_NAME gradebook.txt
                   SAVED ${t}/1.saved.txt
                   LABEL hw11)
# 2: two students in the file, a third is added.
course_output_test(NAME hw11_gradebook_2
                   TARGET hw11_gradebook
                   INPUT ${t}/2.in.txt
                   EXPECTED ${t}/2.expected.txt
                   DATA_NAME gradebook.txt
                   DATA ${t}/2.gradebook.txt
                   SAVED ${t}/2.saved.txt
                   LABEL hw11)
# 3: a broken file - the program stops and doesn't overwrite it.
course_output_test(NAME hw11_gradebook_3
                   TARGET hw11_gradebook
                   EXPECTED ${t}/3.expected.txt
                   DATA_NAME gradebook.txt
                   DATA ${t}/3.gradebook.txt
                   SAVED ${t}/3.gradebook.txt
                   FAILS
                   LABEL hw11)

# input.h and input.cpp are yours, from hw/10-gradebook.
course_file_test(NAME hw11_input
                 FILE ${CMAKE_CURRENT_SOURCE_DIR}/input.cpp
                 REQUIRE "getline(" "getenv("
                 FORBID "TODO"
                 LABEL hw11)

course_file_test(NAME hw11_doxygen
                 FILE ${CMAKE_CURRENT_SOURCE_DIR}/gradebook.h
                 REQUIRE "@file" "struct Student" "enum class Error"
                 FORBID "TODO"
                 LABEL hw11)

# Files through streams: is_open() checked, lines read with getline.
course_file_test(NAME hw11_errors
                 FILE ${CMAKE_CURRENT_SOURCE_DIR}/gradebook.cpp
                 REQUIRE "assert(" "std::ifstream" "std::ofstream" "is_open()" "getline("
                 FORBID "TODO" "fopen("
                 LABEL hw11)

course_file_test(NAME hw11_main
                 FILE ${CMAKE_CURRENT_SOURCE_DIR}/main.cpp
                 REQUIRE "load_students(" "save_students(" "error_text(" "Error::cannot_open"
                 FORBID "TODO"
                 LABEL hw11)
