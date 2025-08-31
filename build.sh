#!/bin/bash
# Exit on error
set -e

# Source files
SOURCES="solution.cpp Orders.cpp"

# Output executable
OUT="solution"

# Compile
echo "Compiling $SOURCES..."
g++ -std=c++14 $SOURCES -o $OUT
echo "Build finished. Executable: $OUT"