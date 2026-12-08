# Homework 2: The semester summary. You don't need to change this file.
add_executable(hw02_summary main.cpp)
target_link_libraries(hw02_summary PRIVATE course_input)

# Two tests with different input: the program has to calculate, not print
# one answer.
course_output_test(NAME hw02_summary_1
                   TARGET hw02_summary
                   INPUT ${CMAKE_CURRENT_SOURCE_DIR}/tests/1.in.txt
                   EXPECTED ${CMAKE_CURRENT_SOURCE_DIR}/tests/1.expected.txt
                   LABEL hw02)

course_output_test(NAME hw02_summary_2
                   TARGET hw02_summary
                   INPUT ${CMAKE_CURRENT_SOURCE_DIR}/tests/2.in.txt
                   EXPECTED ${CMAKE_CURRENT_SOURCE_DIR}/tests/2.expected.txt
                   LABEL hw02)
