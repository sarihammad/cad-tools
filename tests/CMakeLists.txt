# Find GoogleTest
CPMAddPackage("gh:google/googletest#v1.14.0")

# Create test executable
add_executable(cad-tests
    test_vec.cpp
    test_mat.cpp
    test_transform.cpp
    test_jit.cpp
)

target_link_libraries(cad-tests
    PRIVATE
    cad-tools-core
    GTest::gtest
    GTest::gtest_main
)

# Compiler warnings
if(MSVC)
    target_compile_options(cad-tests PRIVATE /W4)
else()
    target_compile_options(cad-tests PRIVATE -Wall -Wextra -Wpedantic)
endif()

# Add test
include(GoogleTest)
gtest_discover_tests(cad-tests)
