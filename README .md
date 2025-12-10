# Prime Counting Benchmark --- README

## Overview

This project benchmarks and verifies the performance of different
prime-counting algorithms written in C. It includes:

-   An optimized Sieve of Eratosthenes implementation using a compact
    `char` array.
-   A brute‑force prime checking/counting method.
-   A benchmarking system that measures execution time and logs results
    into a CSV file.

The purpose is to analyze efficiency differences between algorithms as
input sizes increase.

------------------------------------------------------------------------

## Files and Definitions

### **performance.csv**

The output file where benchmark results are stored.

### **NO_OF_TESTS**

Defines how many input sizes are included in testing.

### **benchmark()**

Runs the target function repeatedly for up to 1 second and returns the
average execution time.

### **test()**

Verifies correctness and writes benchmark data into the CSV file.

------------------------------------------------------------------------

## Features

### ✔ Correctness Testing

Before benchmarking, every input is validated using expected prime-count
values.\
If any result is incorrect, the program stops immediately.

### ✔ Benchmarking

Execution times are computed in milliseconds by averaging multiple runs.

### ✔ CSV Output

Each test writes: - Input value (N) - Expected runtime heuristic -
Measured runtime

### ✔ Optimized Sieve Algorithm

`sieve_using_char()`: - Stores only odd numbers\
- Uses a compact array\
- Minimizes unnecessary operations

### ✔ Brute Force Method

`brute_force()` is included for comparison, though too slow for very
large inputs.

------------------------------------------------------------------------

## How to Run

### **Compile**

``` bash
gcc main.c -lm -o benchmark
```

### **Run**

``` bash
./benchmark
```

### **Output**

A file named **performance.csv** will be generated.

------------------------------------------------------------------------

## Inputs Tested

The default test range includes values from:

    8 up to 16,777,216 (2^24)

------------------------------------------------------------------------

## Program Flow

1.  Validate output of `sieve_using_char()` for each test input.
2.  Benchmark `sieve_using_char()` across all test sizes.
3.  Write results to `performance.csv`.
4.  Finish execution.

------------------------------------------------------------------------

## Customization

You can easily: - Add or remove test inputs. - Benchmark the brute‑force
method by passing it into `test()`. - Modify `NO_OF_TESTS` to match
array size. - Change the heuristic used for estimated performance.

------------------------------------------------------------------------

## Notes

-   Default expected runtime uses:\
    `inputs[i] * log2(log2(inputs[i])) / 800`
-   Benchmarking duration can be increased for more accuracy.
-   Be careful with memory usage for extremely large inputs.

------------------------------------------------------------------------

## End

This README describes how the code works, what it benchmarks, and how to
run or modify it.
