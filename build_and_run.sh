#!/bin/bash
# Exit on error
set -e

# Source files
SOURCES="solution.cpp Orders.cpp"

# Output executable
OUT="solution"

# CSV input file
CSV_FILE="input.csv"

# FIFO/LIFO mode
MODE="fifo"

# Compile
echo "Compiling $SOURCES..."
g++ -std=c++14 $SOURCES -o $OUT
echo "Build finished. Executable: $OUT"

# Run
if [ -f "$CSV_FILE" ]; then
    echo "Running $OUT with $CSV_FILE..."
    ./$OUT $CSV_FILE $MODE
else
    echo "CSV file '$CSV_FILE' not found!"
fi
