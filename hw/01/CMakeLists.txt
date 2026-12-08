# Homework 1: The receipt. You don't need to change this file.
add_executable(hw01_receipt main.cpp)

course_output_test(NAME hw01_receipt
                   TARGET hw01_receipt
                   EXPECTED ${CMAKE_CURRENT_SOURCE_DIR}/tests/expected.txt
                   LABEL hw01)

course_file_test(NAME hw01_algorithm
                 FILE ${CMAKE_CURRENT_SOURCE_DIR}/ALGORITHM.md
                 REQUIRE "```mermaid" "flowchart"
                 FORBID "TODO"
                 LABEL hw01)
