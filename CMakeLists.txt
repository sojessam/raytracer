cmake_minimum_required(VERSION 3.20)

project(
    raytracer
    VERSION 0.1.0
    DESCRIPTION "Student C++ Raytracer Project"
    LANGUAGES CXX
)

# Use C++20 standard across all targets without compiler-specific extensions
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Export compile_commands.json for clangd (used by Zed and VS Code)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Helper interface target for strict compiler warnings
add_library(project_warnings INTERFACE)
if(MSVC)
    target_compile_options(project_warnings INTERFACE /W4 /permissive-)
else()
    target_compile_options(project_warnings INTERFACE -Wall -Wextra -Wpedantic)
endif()

# ------------------------------------------------------------------------------
# Core Library Target (raytracer_core)
# ------------------------------------------------------------------------------
# Putting core logic in a library allows both the CLI executable and the unit
# test runner to link against the exact same code.
add_library(raytracer_core
    src/greeter.cpp
)

target_include_directories(raytracer_core
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)

target_link_libraries(raytracer_core
    PRIVATE
        project_warnings
)

# ------------------------------------------------------------------------------
# Main Executable Target (raytracer)
# ------------------------------------------------------------------------------
add_executable(raytracer
    src/main.cpp
)

target_link_libraries(raytracer
    PRIVATE
        raytracer_core
        project_warnings
)

# ------------------------------------------------------------------------------
# Testing (GoogleTest + CTest)
# ------------------------------------------------------------------------------
option(BUILD_TESTING "Build the unit test suite" ON)

if(BUILD_TESTING)
    enable_testing()

    # Use system-installed GTest if available (e.g., inside the Dev Container),
    # otherwise fetch GoogleTest automatically via CMake FetchContent.
    find_package(GTest QUIET)
    if(NOT GTest_FOUND)
        include(FetchContent)
        FetchContent_Declare(
            googletest
            URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
            DOWNLOAD_EXTRACT_TIMESTAMP TRUE
        )
        # For Windows: Prevent overriding the parent project's compiler/linker settings
        set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
        FetchContent_MakeAvailable(googletest)
    endif()

    add_executable(raytracer_tests
        tests/test_greeter.cpp
    )

    target_link_libraries(raytracer_tests
        PRIVATE
            raytracer_core
            GTest::gtest_main
            project_warnings
    )

    include(GoogleTest)
    gtest_discover_tests(raytracer_tests)
endif()

