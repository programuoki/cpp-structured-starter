# Homework 4: The scholarship. You don't need to change this file.
add_executable(hw04_scholarship main.cpp)
target_link_libraries(hw04_scholarship PRIVATE course_input)

course_output_test(NAME hw04_scholarship_1
                   TARGET hw04_scholarship
                   INPUT ${CMAKE_CURRENT_SOURCE_DIR}/tests/1.in.txt
                   EXPECTED ${CMAKE_CURRENT_SOURCE_DIR}/tests/1.expected.txt
                   LABEL hw04)

course_output_test(NAME hw04_scholarship_2
                   TARGET hw04_scholarship
                   INPUT ${CMAKE_CURRENT_SOURCE_DIR}/tests/2.in.txt
                   EXPECTED ${CMAKE_CURRENT_SOURCE_DIR}/tests/2.expected.txt
                   LABEL hw04)

course_file_test(NAME hw04_debugging
                 FILE ${CMAKE_CURRENT_SOURCE_DIR}/DEBUGGING.md
                 REQUIRE "## Bug 1" "## Bug 2" "## Bug 3"
                 FORBID "TODO"
                 LABEL hw04)
