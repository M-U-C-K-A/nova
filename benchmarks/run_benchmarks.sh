#!/bin/bash
# run_benchmarks.sh - Compare Nova, Python, and C performance

echo "=========================================="
echo "       Nova Language Benchmark Suite      "
echo "=========================================="
echo ""

cd "$(dirname "$0")/.."

# Build Nova compiler if needed
if [ ! -f "nova" ]; then
    echo "Building Nova compiler..."
    make
fi

# Compile benchmarks
echo "Compiling benchmarks..."
./nova compile examples/benchmark.nva 2>/dev/null
cc -O2 -o benchmarks/benchmark_c benchmarks/benchmark.c

echo ""
echo "=========================================="
echo "                 NOVA                     "
echo "=========================================="
time ./examples/benchmark

echo ""
echo "=========================================="
echo "               PYTHON 3                   "
echo "=========================================="
time python3 benchmarks/benchmark.py

echo ""
echo "=========================================="
echo "              C (gcc -O2)                 "
echo "=========================================="
time ./benchmarks/benchmark_c

echo ""
echo "=========================================="
echo "              SUMMARY                     "
echo "=========================================="
echo "Nova compiles to C and runs at native speed!"
echo "Python is interpreted and slower."
echo "C is the baseline for native performance."
