# Checks that FILE contains every REQUIRE text and none of the FORBID texts.
#   cmake -DNAME=... -DFILE=... -DREQUIRE=a|b -DFORBID=c|d -P check_file.cmake

cmake_minimum_required(VERSION 3.21)

# Prints the report as it is and fails the test. message(FATAL_ERROR)
# would re-wrap the lines and squeeze the spaces.
function(course_fail)
    if(ARGC EQUAL 1)
        set(text "${ARGV0}")
    else()
        string(CONCAT text ${ARGN})
    endif()
    message(NOTICE "${text}")
    message(FATAL_ERROR "${NAME}: FAILED")
endfunction()
if(NOT EXISTS ${FILE})
    course_fail("\n=== ${NAME}: FAILED ===\n"
        "File missing: ${FILE}\n")
endif()
file(READ ${FILE} text)

set(problem "")
string(REPLACE "|" ";" require "${REQUIRE}")
foreach(want IN LISTS require)
    string(FIND "${text}" "${want}" at)
    if(at EQUAL -1)
        string(APPEND problem "  missing: ${want}\n")
    endif()
endforeach()
string(REPLACE "|" ";" forbid "${FORBID}")
foreach(bad IN LISTS forbid)
    string(FIND "${text}" "${bad}" at)
    if(NOT at EQUAL -1)
        string(APPEND problem "  still there: ${bad}\n")
    endif()
endforeach()

if(NOT problem STREQUAL "")
    course_fail("\n=== ${NAME}: FAILED ===\n"
        "File: ${FILE}\n${problem}")
endif()
