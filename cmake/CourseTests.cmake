# Test helpers, used by tests/ and hw/NN/CMakeLists.txt.

set(COURSE_CMAKE_DIR ${CMAKE_CURRENT_LIST_DIR})

# An empty file: a program without INPUT gets empty input instead of waiting
# for the keyboard.
set(COURSE_EMPTY_INPUT ${CMAKE_BINARY_DIR}/course-empty-input.txt)
file(WRITE ${COURSE_EMPTY_INPUT} "")

# course_output_test(NAME n TARGET t EXPECTED file [INPUT file] [MESSAGE text] LABEL l
#                    [DATA_NAME name [DATA file] [SAVED file]] [FAILS])
# Runs the program and compares its output with the EXPECTED file. MESSAGE
# (optional) says what to fix when the output differs.
# DATA_NAME: the program works in its own empty folder; DATA is copied there
# as DATA_NAME, and SAVED is compared with what the program wrote to it.
# FAILS: the program must end with an error code (not 0).
function(course_output_test)
    cmake_parse_arguments(T "FAILS" "NAME;TARGET;EXPECTED;INPUT;MESSAGE;LABEL;DATA;DATA_NAME;SAVED"
                          "" ${ARGN})
    if(NOT T_INPUT)
        set(T_INPUT ${COURSE_EMPTY_INPUT})
    endif()
    add_test(NAME ${T_NAME}
             COMMAND ${CMAKE_COMMAND}
                     -DNAME=${T_NAME}
                     -DPROGRAM=$<TARGET_FILE:${T_TARGET}>
                     -DEXPECTED=${T_EXPECTED}
                     -DINPUT=${T_INPUT}
                     "-DMESSAGE=${T_MESSAGE}"
                     "-DDATA=${T_DATA}"
                     "-DDATA_NAME=${T_DATA_NAME}"
                     "-DSAVED=${T_SAVED}"
                     -DFAILS=${T_FAILS}
                     -DWORKDIR=${CMAKE_CURRENT_BINARY_DIR}/${T_NAME}.d
                     -P ${COURSE_CMAKE_DIR}/run_and_compare.cmake)
    set_tests_properties(${T_NAME} PROPERTIES LABELS "${T_LABEL}" TIMEOUT 10)
endfunction()

# course_file_test(NAME n FILE f LABEL l [REQUIRE text...] [FORBID text...])
# Checks that a file contains (REQUIRE) or does not contain (FORBID) text.
function(course_file_test)
    cmake_parse_arguments(T "" "NAME;FILE;LABEL" "REQUIRE;FORBID" ${ARGN})
    string(REPLACE ";" "|" require "${T_REQUIRE}")
    string(REPLACE ";" "|" forbid "${T_FORBID}")
    add_test(NAME ${T_NAME}
             COMMAND ${CMAKE_COMMAND}
                     -DNAME=${T_NAME}
                     -DFILE=${T_FILE}
                     "-DREQUIRE=${require}"
                     "-DFORBID=${forbid}"
                     -P ${COURSE_CMAKE_DIR}/check_file.cmake)
    set_tests_properties(${T_NAME} PROPERTIES LABELS "${T_LABEL}" TIMEOUT 10)
endfunction()

# course_stop_test(NAME n TARGET t MESSAGE text LABEL l)
# The program calls a function with invalid data: the test passes only when
# the program stops with an error (e.g. an assert on a precondition). MESSAGE
# says what to fix when it does not stop.
function(course_stop_test)
    cmake_parse_arguments(T "" "NAME;TARGET;MESSAGE;LABEL" "" ${ARGN})
    add_test(NAME ${T_NAME}
             COMMAND ${CMAKE_COMMAND}
                     -DNAME=${T_NAME}
                     -DPROGRAM=$<TARGET_FILE:${T_TARGET}>
                     "-DMESSAGE=${T_MESSAGE}"
                     -P ${COURSE_CMAKE_DIR}/expect_stop.cmake)
    set_tests_properties(${T_NAME} PROPERTIES LABELS "${T_LABEL}" TIMEOUT 10)
endfunction()

# course_unit_test(NAME n SOURCES files... [LIBS libs...] LABEL l)
# A program with assert() tests. assert always works, in Release too.
function(course_unit_test)
    cmake_parse_arguments(T "" "NAME;LABEL" "SOURCES;LIBS" ${ARGN})
    add_executable(${T_NAME} ${T_SOURCES})
    target_compile_options(${T_NAME} PRIVATE -UNDEBUG)
    if(T_LIBS)
        target_link_libraries(${T_NAME} PRIVATE ${T_LIBS})
    endif()
    add_test(NAME ${T_NAME} COMMAND ${T_NAME})
    set_tests_properties(${T_NAME} PROPERTIES LABELS "${T_LABEL}" TIMEOUT 10)
endfunction()

# course_data(file...)
# Copies a program's data files to where CLion's Run and Debug start it - the
# build folder (build/debug or cmake-build-debug) - and next to the program
# too. Nothing needs setting in CLion. When the file changes, the next Build
# copies it again; edit the original, not the copy.
function(course_data)
    foreach(file ${ARGN})
        get_filename_component(name ${file} NAME)
        configure_file(${file} ${CMAKE_BINARY_DIR}/${name} COPYONLY)
        configure_file(${file} ${CMAKE_CURRENT_BINARY_DIR}/${name} COPYONLY)
    endforeach()
endfunction()
