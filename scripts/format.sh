#!/bin/bash

# Format all C++ source files using clang-format

set -e

# Find all C++ files and format them
find include src viewer codegen examples tests bench -name "*.cpp" -o -name "*.hpp" -o -name "*.c" -o -name "*.h" | \
    xargs clang-format -i --style=file

echo "All C++ files have been formatted."
