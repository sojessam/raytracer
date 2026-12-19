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
# Third-party dependencies
# ------------------------------------------------------------------------------
include(FetchContent)

# LodePNG: Lightweight, dependency-free PNG encoder and decoder (pinned to commit 7b2893e)
FetchContent_Declare(
    lodepng
    GIT_REPOSITORY https://github.com/lvandeve/lodepng.git
    GIT_TAG 7b2893e35891c0c85bee5595caafaf3c2044b409
)
FetchContent_GetProperties(lodepng)
if(NOT lodepng_POPULATED)
    FetchContent_Populate(lodepng)
    add_library(lodepng STATIC
        ${lodepng_SOURCE_DIR}/lodepng.cpp
        ${lodepng_SOURCE_DIR}/lodepng.h
    )
    target_include_directories(lodepng SYSTEM PUBLIC ${lodepng_SOURCE_DIR})
endif()

# stb: single-header image libraries; stb_image_write encodes JPEG, stb_image
# decodes it in the tests (pinned to commit 6b5799b, see ADR 0008)
FetchContent_Declare(
    stb
    GIT_REPOSITORY https://github.com/nothings/stb.git
    GIT_TAG 6b5799bae8a1fe3792691ef4b72ae26434c3e799
)
FetchContent_MakeAvailable(stb)
add_library(stb INTERFACE)
target_include_directories(stb SYSTEM INTERFACE ${stb_SOURCE_DIR})

# JSON for scene files and network messages (v3.12.0, see ADR 0012 and 0016).
FetchContent_Declare(
    nlohmann_json
    GIT_REPOSITORY https://github.com/nlohmann/json.git
    GIT_TAG 65ee68451d8eb2b5f3a30b410476ab83deb3289b
)
FetchContent_MakeAvailable(nlohmann_json)

# ------------------------------------------------------------------------------
# Core Library Target (raytracer_core)
# ------------------------------------------------------------------------------
# Putting core logic in a library allows both the CLI executable and the unit
# test runner to link against the exact same code.
add_library(raytracer_core
    src/greeter.cpp
    src/math/vector.cpp
    src/math/ray.cpp
    src/geometry/sphere.cpp
    src/geometry/plane.cpp
    src/geometry/triangle.cpp
    src/geometry/mesh.cpp
    src/render/camera.cpp
    src/render/colour.cpp
    src/render/image.cpp
    src/render/light.cpp
    src/render/ray_tracer.cpp
    src/io/png_saver.cpp
    src/io/jpeg_saver.cpp
    src/io/obj_loader.cpp
    src/io/scene_loader.cpp
    src/material/flat_shader.cpp
    src/material/lambert_shader.cpp
    src/material/mirror.cpp
    src/scene/scene.cpp
    src/net/connection.cpp
    src/net/listener.cpp
    src/net/message.cpp
    src/net/worker.cpp
    src/net/controller.cpp
    src/net/readable.cpp
    src/net/base64.cpp
    src/net/scene_message.cpp
    src/net/render_job.cpp
    src/net/worker_session.cpp
    src/net/sha256.cpp
    src/net/run_clock.cpp
    src/net/run_report.cpp
    src/io/read_file.cpp
)

target_include_directories(raytracer_core
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)

# Messages between controller and workers are JSON objects (ADR 0016); the
# controller serves each worker on its own thread (ADR 0017).
find_package(Threads REQUIRED)
target_link_libraries(raytracer_core
    PUBLIC
        nlohmann_json::nlohmann_json
        Threads::Threads
    PRIVATE
        lodepng
        stb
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
# Testing (Catch2 + CTest)
# ------------------------------------------------------------------------------
option(BUILD_TESTING "Build the unit test suite" ON)

if(BUILD_TESTING)
    enable_testing()

    # Use system-installed Catch2 v3 if available, otherwise fetch via FetchContent.
    find_package(Catch2 3 QUIET)
    if(NOT Catch2_FOUND)
        include(FetchContent)
        FetchContent_Declare(
            Catch2
            GIT_REPOSITORY https://github.com/catchorg/Catch2.git
            GIT_TAG v3.5.4
        )
        FetchContent_MakeAvailable(Catch2)
        list(APPEND CMAKE_MODULE_PATH ${catch2_SOURCE_DIR}/extras)
    endif()

    add_executable(raytracer_tests
        tests/test_greeter.cpp
        tests/math/test_vector.cpp
        tests/math/test_ray.cpp
        tests/geometry/test_hit_info.cpp
        tests/geometry/test_sphere.cpp
        tests/geometry/test_plane.cpp
        tests/geometry/test_triangle.cpp
        tests/geometry/test_mesh.cpp
        tests/scene/test_scene.cpp
        tests/render/test_camera.cpp
        tests/render/test_colour.cpp
        tests/render/test_image.cpp
        tests/render/test_light.cpp
        tests/render/test_ray_tracer.cpp
        tests/io/test_png_saver.cpp
        tests/io/test_jpeg_saver.cpp
        tests/io/test_obj_loader.cpp
        tests/io/test_scene_loader.cpp
        tests/material/test_flat_shader.cpp
        tests/material/test_lambert_shader.cpp
        tests/material/test_mirror.cpp
        tests/net/test_connection.cpp
        tests/net/test_listener.cpp
        tests/net/test_message.cpp
        tests/net/test_worker.cpp
        tests/net/test_controller.cpp
        tests/net/test_base64.cpp
        tests/net/test_scene_message.cpp
        tests/net/test_render_job.cpp
        tests/net/test_worker_session.cpp
        tests/net/test_sha256.cpp
        tests/net/test_run_clock.cpp
        tests/net/test_run_report.cpp
        tests/io/test_read_file.cpp
    )

    target_link_libraries(raytracer_tests
        PRIVATE
            raytracer_core
            lodepng
            stb
            Catch2::Catch2WithMain
            project_warnings
    )

    include(CTest)
    include(Catch)
    catch_discover_tests(raytracer_tests)
endif()
