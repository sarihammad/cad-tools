cmake_minimum_required(VERSION 3.20)
project(cad-tools VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Options
option(CADTOOLS_BUILD_VIEWER "Build OpenGL viewer" ON)
option(CADTOOLS_BUILD_CODEGEN "Build JIT codegen module" ON)
option(CADTOOLS_BUILD_TESTS "Build unit tests" ON)
option(CADTOOLS_BUILD_BENCH "Build benchmarks" ON)
option(CADTOOLS_BUILD_EXAMPLES "Build examples" ON)

# Include CPM
include(cmake/CPM.cmake)

# Find LLVM
if(CADTOOLS_BUILD_CODEGEN)
    find_package(LLVM 15 REQUIRED)
    if(LLVM_FOUND)
        message(STATUS "LLVM found: ${LLVM_VERSION}")
        add_definitions(-DCADTOOLS_LLVM_AVAILABLE)
    else()
        message(WARNING "LLVM not found, disabling JIT codegen")
        set(CADTOOLS_BUILD_CODEGEN OFF)
        add_definitions(-DCADTOOLS_LLVM_DISABLED)
    endif()
else()
    add_definitions(-DCADTOOLS_LLVM_DISABLED)
endif()

# Core library
add_library(cad-tools-core
    src/vec.cpp
    src/mat.cpp
    src/quat.cpp
    src/transform.cpp
    src/aabb.cpp
    src/mesh.cpp
    src/simd.cpp
)

target_include_directories(cad-tools-core PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

# Dependencies for core
CPMAddPackage("gh:fmtlib/fmt#10.1.0")
CPMAddPackage("gh:gabime/spdlog#v1.12.0")
CPMAddPackage("gh:syoyo/tinyobjloader#v2.0.0rc13")

target_link_libraries(cad-tools-core PRIVATE
    fmt::fmt
    spdlog::spdlog
)

# Add tinyobjloader if available
if(TARGET tinyobjloader::tinyobjloader)
    target_link_libraries(cad-tools-core PRIVATE tinyobjloader::tinyobjloader)
elseif(TARGET tinyobjloader)
    target_link_libraries(cad-tools-core PRIVATE tinyobjloader)
endif()

# Compiler warnings
if(MSVC)
    target_compile_options(cad-tools-core PRIVATE /W4)
else()
    target_compile_options(cad-tools-core PRIVATE -Wall -Wextra -Wpedantic)
endif()

# Viewer
if(CADTOOLS_BUILD_VIEWER)
    add_subdirectory(viewer)
endif()

# Codegen
if(CADTOOLS_BUILD_CODEGEN)
    add_subdirectory(codegen)
endif()

# Tests
if(CADTOOLS_BUILD_TESTS)
    add_subdirectory(tests)
endif()

# Benchmarks
if(CADTOOLS_BUILD_BENCH)
    add_subdirectory(bench)
endif()

# Examples
if(CADTOOLS_BUILD_EXAMPLES)
    add_subdirectory(examples)
endif()

# Include clang-tidy support
include(cmake/clang-tidy.cmake)

# Install
install(TARGETS cad-tools-core
    LIBRARY DESTINATION lib
    ARCHIVE DESTINATION lib
    RUNTIME DESTINATION bin
    INCLUDES DESTINATION include
)

install(DIRECTORY include/ DESTINATION include)
