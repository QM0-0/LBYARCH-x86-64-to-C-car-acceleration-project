# Car Acceleration: C and x86-64 Assembly Interface

## Group members
- Mark Raphael Daming
- TODO: partner's name (delete this line if working alone)

## Overview
Computes the acceleration of Y cars stored in a Y x 3 matrix of single-precision floats
(initial velocity in km/h, final velocity in km/h, time in seconds).
The result is an integer in m/s^2.

    acceleration = ((Vf - Vi) * 1000 / 3600) / T

| Part | Responsibility |
|---|---|
| C (`src/main.c`) | Reads input, allocates memory, calls the assembly function, prints and checks output |
| x86-64 (`src/acceleration.asm`) | Converts km/h to m/s, computes acceleration, converts float to integer |

The assembly function uses scalar SIMD registers (XMM) and scalar floating-point
instructions: `movss`, `subss`, `mulss`, `divss`, `cvtss2si`.
`cvtss2si` rounds to the nearest integer (for example, 1.72 becomes 2).

## Files
    src/acceleration.asm   assembly function (Windows x64 and Linux)
    src/acceleration.h     function prototype
    src/main.c             main program
    src/benchmark.c        timing program
    src/reference.h        C version used for the correctness check
    build.bat              Windows build
    Makefile               Linux build
    sample_input.txt       sample matrix

## How to build and run
Windows (NASM and 64-bit MinGW-w64 gcc in PATH), in Command Prompt:

    build.bat
    accel.exe < sample_input.txt
    benchmark.exe

Linux (nasm, gcc, make):

    make
    ./accel < sample_input.txt
    ./benchmark

Input format: the number of cars, then one `Vi, Vf, T` row per car. T must be greater than 0.

## Program output with correctness check
![Program output](screenshots/output.png)

Text output for the sample input (Linux; typed input is not echoed because it was redirected from a file):

```
Enter number of cars (Y): Enter each row as: Vi, Vf, T

Acceleration (m/s^2):
2
3
5

Correctness check (x86-64 vs C):
Car    x86-64   C        Status
1      2        2        OK
2      3        3        OK
3      5        5        OK
3 of 3 rows match: PASSED
```

## Execution time (assembly function only)
Test machine: cloud virtual machine, Intel Xeon @ 2.10 GHz (2 vCPUs), Ubuntu 24.04,
gcc 13.3.0, NASM 2.16.01.

Method: random inputs with a fixed seed (Vi 0-100, Vf 100-250, T 2-20). For each Y, there are
30 timed runs. Each run calls the function 1000 times and divides by 1000, because one call
with a small Y is too short to time reliably. Input generation, memory allocation, printing
and checking are outside the timed region (the 1000-iteration call loop is inside it).

```
Runs per size: 30, calls per run: 1000

Y        Average (ns)     Min (ns)         Max (ns)         ns per car   Check
10       22.7             21.6             53.8             2.27         PASSED (10/10)
100      281.8            215.5            1258.8           2.82         PASSED (100/100)
1000     2241.6           2181.6           2320.2           2.24         PASSED (1000/1000)
10000    22820.2          22138.6          24258.1          2.28         PASSED (10000/10000)
```

### Analysis
- **Linear growth.** From Y = 100 to 1000 to 10000, the minimum time grows about tenfold each
  step (215.5, 2181.6, 22138.6 ns). This matches one pass over the rows, O(Y).
- **Cost per car** is about 2.2 to 2.3 ns based on the averages for Y = 10, 1000 and 10000.
- **Outlier at Y = 100.** Its average (281.8 ns, 2.82 ns per car) is raised by at least one slow
  run (maximum 1258.8 ns), while its minimum (215.5 ns) follows the linear trend. A likely cause
  is an interruption by the operating system or virtual machine.
- **Likely bottleneck.** Each row does two `divss` instructions, which are generally much slower
  than scalar add, subtract or multiply. We did not profile this separately.
- **Possible improvement.** Packed SIMD (for example `divps`) could process several cars at once.
  It was not used because the requirement is scalar SIMD.
- **Largest size.** Y = 10000 ran without problems.

## Correctness check
Both programs compare every assembly result with a C version of the same single-precision
formula. All rows matched for the sample input and for Y = 10, 100, 1000 and 10000.
The sample input gives 2, 3, 5, which matches the expected output in the specification.
