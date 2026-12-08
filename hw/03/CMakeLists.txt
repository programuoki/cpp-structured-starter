# Homework 3: Exam results. You don't need to change this file.
add_executable(hw03_results main.cpp)
target_link_libraries(hw03_results PRIVATE course_input)

# 1: a usual group and one invalid score. 2: an invalid number of students,
# the limits 0 and 100.
course_output_test(NAME hw03_results_1
                   TARGET hw03_results
                   INPUT ${CMAKE_CURRENT_SOURCE_DIR}/tests/1.in.txt
                   EXPECTED ${CMAKE_CURRENT_SOURCE_DIR}/tests/1.expected.txt
                   LABEL hw03)

course_output_test(NAME hw03_results_2
                   TARGET hw03_results
                   INPUT ${CMAKE_CURRENT_SOURCE_DIR}/tests/2.in.txt
                   EXPECTED ${CMAKE_CURRENT_SOURCE_DIR}/tests/2.expected.txt
                   LABEL hw03)
