cmake_minimum_required(VERSION 3.20)
project(lab_06 LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    message(FATAL_ERROR "Use GNU GCC: configure with -DCMAKE_CXX_COMPILER=g++")
endif()
add_compile_options(-Wall -Wextra -Wpedantic -g -fsanitize=address -fno-omit-frame-pointer)
add_link_options(-fsanitize=address)

find_package(GTest QUIET)
if(NOT GTest_FOUND)
    include(FetchContent)
    FetchContent_Declare(
        googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG v1.15.2
    )
    FetchContent_MakeAvailable(googletest)
endif()

add_library(lab06_lib
    src/book_criterion.cpp
    src/date.cpp
    src/entities.cpp
    src/input.cpp
    src/library_commands.cpp
    src/library_queries.cpp
    src/library_storage.cpp
    src/loan.cpp
    src/menu.cpp
    src/registries.cpp
)
target_include_directories(lab06_lib PUBLIC include)

add_executable(lab06_main src/main.cpp)
target_link_libraries(lab06_main PRIVATE lab06_lib)

add_executable(tests test/library_commands_test.cpp test/library_queries_test.cpp)
target_link_libraries(tests PRIVATE lab06_lib GTest::gtest_main)
enable_testing()
include(GoogleTest)
gtest_discover_tests(tests DISCOVERY_TIMEOUT 60)
