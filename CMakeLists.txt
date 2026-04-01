cmake_minimum_required(VERSION 3.10)
project(problem_033)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(code code.cpp)

add_executable(test_public3 tests/public3.cpp)
target_include_directories(test_public3 PRIVATE ${CMAKE_SOURCE_DIR})
