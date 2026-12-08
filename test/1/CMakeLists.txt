# Practice test 1: two practice tasks. You don't need to change this file.
# They give no points: they are only for checking yourself.
add_executable(test1_numbers numbers.cpp)
target_link_libraries(test1_numbers PRIVATE course_input)

add_executable(test1_rising rising.cpp)
target_link_libraries(test1_rising PRIVATE course_input)

# numbers 1: six numbers. 2: an invalid count and a single number.
# rising 1: the longest run in the middle. 2: runs of equal length, falling.
foreach(task numbers rising)
    foreach(n 1 2)
        course_output_test(NAME test1_${task}_${n}
                           TARGET test1_${task}
                           INPUT ${CMAKE_CURRENT_SOURCE_DIR}/tests/${task}-${n}.in.txt
                           EXPECTED ${CMAKE_CURRENT_SOURCE_DIR}/tests/${task}-${n}.expected.txt
                           LABEL test1)
    endforeach()
    course_file_test(NAME test1_${task}_contracts
                     FILE ${CMAKE_CURRENT_SOURCE_DIR}/${task}.cpp
                     REQUIRE "assert("
                     FORBID "TODO"
                     LABEL test1)
endforeach()
