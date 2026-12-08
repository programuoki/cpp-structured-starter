# Homework 7: The gradebook, version 2: modules. You don't need to change
# this file.

# gradebook.cpp is a library and main.cpp uses it (like p07_daytime in topic 7).
add_library(hw07_gradebook_lib STATIC gradebook.cpp)
target_include_directories(hw07_gradebook_lib PUBLIC .)
target_link_libraries(hw07_gradebook_lib PUBLIC course_input)

add_executable(hw07_gradebook main.cpp)
target_link_libraries(hw07_gradebook PRIVATE hw07_gradebook_lib)

# Function tests: unit_tests.cpp calls the functions through gradebook.h.
course_unit_test(NAME hw07_functions
                 SOURCES unit_tests.cpp gradebook.cpp
                 LIBS course_input
                 LABEL hw07)

# average(grades, 0) breaks the precondition: your assert must stop the
# program.
add_executable(hw07_precondition precondition.cpp gradebook.cpp)
target_compile_options(hw07_precondition PRIVATE -UNDEBUG)
target_link_libraries(hw07_precondition PRIVATE course_input)
course_stop_test(NAME hw07_precondition
                 TARGET hw07_precondition
                 MESSAGE "average(grades, 0) must stop at an assert that checks the precondition count >= 1."
                 LABEL hw07)

# The same three tests as in topic 6: the program behaves the same.
foreach(n 1 2 3)
    course_output_test(NAME hw07_gradebook_${n}
                       TARGET hw07_gradebook
                       INPUT ${CMAKE_CURRENT_SOURCE_DIR}/tests/${n}.in.txt
                       EXPECTED ${CMAKE_CURRENT_SOURCE_DIR}/tests/${n}.expected.txt
                       LABEL hw07)
endforeach()

# gradebook.h: Doxygen comments.
course_file_test(NAME hw07_doxygen
                 FILE ${CMAKE_CURRENT_SOURCE_DIR}/gradebook.h
                 REQUIRE "/**" "@file" "@brief" "@param" "@return" "@pre"
                 FORBID "TODO"
                 LABEL hw07)

course_file_test(NAME hw07_contracts
                 FILE ${CMAKE_CURRENT_SOURCE_DIR}/gradebook.cpp
                 REQUIRE "gradebook.h" "assert("
                 FORBID "TODO"
                 LABEL hw07)

# main.cpp: only main, MAX_GRADES comes from gradebook.h, and the names
# keep their gradebook:: prefix.
course_file_test(NAME hw07_main
                 FILE ${CMAKE_CURRENT_SOURCE_DIR}/main.cpp
                 REQUIRE "gradebook.h"
                 FORBID "TODO" "MAX_GRADES = 30" "using namespace"
                 LABEL hw07)
