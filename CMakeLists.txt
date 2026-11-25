cmake_minimum_required(VERSION 3.20)
project(oop_lab5_sem3 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(ENABLE_ASAN "Enable AddressSanitizer" OFF)

function(set_lab_flags target)
    if(MSVC)
        target_compile_options(${target} PRIVATE /W4 /utf-8)
        if(ENABLE_ASAN)
            target_compile_options(${target} PRIVATE /fsanitize=address)
            target_link_options(${target} PRIVATE /INCREMENTAL:NO)
        endif()
    else()
        target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic)
        if(ENABLE_ASAN)
            target_compile_options(${target} PRIVATE -fsanitize=address -fno-omit-frame-pointer)
            target_link_options(${target} PRIVATE -fsanitize=address)
        endif()
    endif()
endfunction()

add_library(employee_tree
        employee.cpp
        employee_selector.cpp
        employee_selection.cpp
        employee_tree.cpp
)
target_include_directories(employee_tree PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
set_lab_flags(employee_tree)

add_executable(lab5 main.cpp)
target_link_libraries(lab5 PRIVATE employee_tree)
set_lab_flags(lab5)

include(CTest)

if(BUILD_TESTING)
    find_package(GTest QUIET)
    if(NOT GTest_FOUND)
        include(FetchContent)
        if(POLICY CMP0135)
            cmake_policy(SET CMP0135 NEW)
        endif()
        FetchContent_Declare(
                googletest
                URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
        )
        set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
        FetchContent_MakeAvailable(googletest)
    endif()

    add_executable(lab_05_tests test_employee_tree.cpp)
    target_link_libraries(lab_05_tests PRIVATE employee_tree GTest::gtest_main)
    set_lab_flags(lab_05_tests)

    include(GoogleTest)
    gtest_discover_tests(lab_05_tests)
endif()
