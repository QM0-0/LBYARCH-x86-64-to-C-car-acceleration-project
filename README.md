# Car Acceleration: C and x86-64 Assembly Interface

## Group Member (Solo)
- Mark Raphael M. Daming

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
    src/acceleration.asm   assembly function (Windows x64)
    src/acceleration.h     function prototype
    src/main.c             main program
    src/benchmark.c        timing program
    src/reference.h        C version used for the correctness check
    build.bat              build script
    sample_input.txt       sample matrix

## How to build and run
Requires Windows, NASM and 64-bit MinGW-w64 gcc in PATH. In Command Prompt:

    build.bat
    accel.exe
    benchmark.exe

Type the input when asked, or run `accel.exe < sample_input.txt`. You can also drag
`sample_input.txt` onto `accel.exe`.

Input format: the number of cars, then one `Vi, Vf, T` row per car. T must be greater than 0.

## Program output with correctness check
![Program output](screenshots/output.png)

Text output for the sample input:

```
Enter No. of Cars: 3

Enter Each Row as: (Vi, Vf, T)
0.0, 62.5, 10.1
60.0, 122.3, 5.5
30.0, 160.7, 7.8

Acceleration (m/s^2):
Car 1: 2
Car 2: 3
Car 3: 5

Correctness Check (x86-64 vs C):
Car    x86-64   C        Status
1      2        2        OK
2      3        3        OK
3      5        5        OK

Result: 3 of 3 rows match: PASSED

Press any key to exit...
```

## Execution time (assembly function only)
Test machine:
- Processor: 11th Gen Intel Core i5-11400H @ 2.70 GHz
- Operating system: Microsoft Windows 11 Home Single Language
- Compiler: gcc 13.2.0 (MinGW-W64 x86_64-ucrt-posix-seh)
- Assembler: NASM 2.16.01

Method: random inputs with a fixed seed (Vi 0-100, Vf 100-250, T 2-20). For each Y, there are
30 timed runs. Each run calls the function 1000 times and divides by 1000, because one call
with a small Y is too short to time reliably. Input generation, memory allocation, printing
and checking are outside the timed region (the 1000-iteration call loop is inside it).

![Benchmark output](screenshots/benchmark.png)

```
Runs per size: 30, calls per run: 1000

Y        Average (ns)     Min (ns)         Max (ns)         ns per car   Check
10       15.4             15.2             15.8             1.54         PASSED (10/10)
100      153.6            152.8            163.1            1.54         PASSED (100/100)
1000     1541.3           1502.8           1608.2           1.54         PASSED (1000/1000)
10000    14555.7          14033.1          15683.0          1.46         PASSED (10000/10000)
```

### Analysis
- **Linear growth.** Each tenfold increase in Y increased the average time by about tenfold:
  15.4 to 153.6 ns (9.97x), 153.6 to 1541.3 ns (10.03x), and 1541.3 to 14555.7 ns (9.44x).
  This matches one pass over the rows, O(Y).
- **Cost per car** stayed at 1.54 ns for Y = 10, 100 and 1000, and was slightly lower at
  1.46 ns for Y = 10000. We did not investigate the cause of this difference.
- **Consistency.** For every size, the minimum and maximum were within 8% of the average.
- **Likely bottleneck.** Each row does two `divss` instructions, which are generally much slower
  than scalar add, subtract or multiply. We did not profile this separately.
- **Possible improvement.** Packed SIMD (for example `divps`) could process several cars at once.
  It was not used because the requirement is scalar SIMD.
- **Largest size.** Y = 10000 ran without problems, averaging about 14.6 microseconds per call.

## Correctness check
Both programs compare every assembly result with a C version of the same single-precision
formula. All rows matched for Y = 10, 100, 1000 and 10000.
The sample input gives 2, 3, 5, which matches the expected output in the specification.
