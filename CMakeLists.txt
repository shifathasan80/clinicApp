cmake_minimum_required(VERSION 3.14)
project(ClinicApp VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(ENABLE_COVERAGE "Build with gcov coverage instrumentation" OFF)
option(ENABLE_CLANG_TIDY "Run clang-tidy static analysis on the application library" OFF)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_library(clinic_lib
    src/models.cpp
    src/payment.cpp
    src/discount.cpp
    src/observer.cpp
    src/services.cpp
    src/facade.cpp)
target_include_directories(clinic_lib PUBLIC include)
target_compile_options(clinic_lib PRIVATE -Wall -Wextra -Wpedantic)

if(ENABLE_CLANG_TIDY)
    find_program(CLANG_TIDY_EXE NAMES clang-tidy)
    if(CLANG_TIDY_EXE)
        set_target_properties(clinic_lib PROPERTIES CXX_CLANG_TIDY "${CLANG_TIDY_EXE}")
    else()
        message(WARNING "clang-tidy not found; static analysis skipped")
    endif()
endif()

if(ENABLE_COVERAGE)
    target_compile_options(clinic_lib PUBLIC --coverage -O0 -g)
    target_link_options(clinic_lib PUBLIC --coverage)
endif()

add_executable(clinic_app src/main.cpp)
target_link_libraries(clinic_app PRIVATE clinic_lib)

# ---- Tests (GoogleTest + GoogleMock) ----
enable_testing()
include(FetchContent)
FetchContent_Declare(googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

file(GLOB TEST_SOURCES CONFIGURE_DEPENDS tests/*.cpp)
add_executable(clinic_tests ${TEST_SOURCES})
target_link_libraries(clinic_tests PRIVATE clinic_lib gmock_main)

include(GoogleTest)
gtest_discover_tests(clinic_tests)
