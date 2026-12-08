# Practice test 2: two practice tasks. You don't need to change this file.
# They give no points: they are only for checking yourself.
add_executable(test2_words words.cpp)
target_link_libraries(test2_words PRIVATE course_input)

add_executable(test2_shopping shopping.cpp)
# shopping.txt - a sample for running with ▶ (the tests use their own files).
course_data(shopping.txt)

# words 1: a sentence with punctuation. 2: spaces and Lithuanian letters.
foreach(n 1 2)
    course_output_test(NAME test2_words_${n}
                       TARGET test2_words
                       INPUT ${CMAKE_CURRENT_SOURCE_DIR}/tests/words-${n}.in.txt
                       EXPECTED ${CMAKE_CURRENT_SOURCE_DIR}/tests/words-${n}.expected.txt
                       LABEL test2)
endforeach()

# shopping 1: six items. 2: a bad line 3. 3: no file.
course_output_test(NAME test2_shopping_1
                   TARGET test2_shopping
                   EXPECTED ${CMAKE_CURRENT_SOURCE_DIR}/tests/shopping-1.expected.txt
                   DATA_NAME shopping.txt
                   DATA ${CMAKE_CURRENT_SOURCE_DIR}/tests/shopping-1.txt
                   LABEL test2)
course_output_test(NAME test2_shopping_2
                   TARGET test2_shopping
                   EXPECTED ${CMAKE_CURRENT_SOURCE_DIR}/tests/shopping-2.expected.txt
                   DATA_NAME shopping.txt
                   DATA ${CMAKE_CURRENT_SOURCE_DIR}/tests/shopping-2.txt
                   FAILS
                   LABEL test2)
course_output_test(NAME test2_shopping_3
                   TARGET test2_shopping
                   EXPECTED ${CMAKE_CURRENT_SOURCE_DIR}/tests/shopping-3.expected.txt
                   DATA_NAME shopping.txt
                   FAILS
                   LABEL test2)

course_file_test(NAME test2_words_contracts
                 FILE ${CMAKE_CURRENT_SOURCE_DIR}/words.cpp
                 REQUIRE "assert("
                 FORBID "TODO"
                 LABEL test2)
course_file_test(NAME test2_shopping_contracts
                 FILE ${CMAKE_CURRENT_SOURCE_DIR}/shopping.cpp
                 REQUIRE "assert(" "new " "delete[]" "getline("
                 FORBID "TODO" "MAX_ITEMS" "std::vector" "malloc("
                 LABEL test2)
