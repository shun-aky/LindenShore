#!/bin/bash
# Exit on error
set -e

# Source files
SOURCES="Orders.cpp test.cpp"

# Output executable
OUT="runTests"

# Compile
echo "Compiling $SOURCES..."
g++ -std=c++14 $SOURCES -lgtest -lgtest_main -lpthrea -o $OUT
echo "Build finished. Executable: $OUT"
