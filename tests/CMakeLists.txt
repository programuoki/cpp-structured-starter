# Tests of input.h: does the helper library behave as documented.
add_executable(input_demo input_demo.cpp)
target_link_libraries(input_demo PRIVATE course_input)
course_output_test(NAME course_input
                   TARGET input_demo
                   INPUT ${CMAKE_CURRENT_SOURCE_DIR}/input_demo.in.txt
                   EXPECTED ${CMAKE_CURRENT_SOURCE_DIR}/input_demo.expected.txt
                   LABEL course)
