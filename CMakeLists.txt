cmake_minimum_required(VERSION 3.16)
project(lab5 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(lab5 main.cpp)
target_include_directories(lab5 PRIVATE include)

add_executable(lab5_tests tests/tests.cpp)
target_include_directories(lab5_tests PRIVATE include)

enable_testing()
foreach(test
    unique_empty unique_raw unique_scope unique_move unique_release
    unique_reset unique_swap unique_operators unique_deleter
    shared_empty shared_raw shared_copy shared_move shared_lifetime
    shared_reset_swap shared_self_assignment exception_safety)
    add_test(NAME ${test} COMMAND lab5_tests ${test})
endforeach()
