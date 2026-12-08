cmake_minimum_required(VERSION 3.14)
project(caesar_cipher CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
if(NOT MSVC)
  add_compile_options(-Wall -Wextra -Wpedantic -Werror)
endif()

add_library(caesar src/caesar.cpp)
target_include_directories(caesar PUBLIC src)

add_executable(caesar_cli src/main.cpp)
target_link_libraries(caesar_cli PRIVATE caesar)
set_target_properties(caesar_cli PROPERTIES OUTPUT_NAME caesar)

enable_testing()
add_executable(test_caesar tests/test_caesar.cpp)
target_link_libraries(test_caesar PRIVATE caesar)
add_test(NAME caesar_tests COMMAND test_caesar)
