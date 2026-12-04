# Car Acceleration: C and x86-64 Assembly

Video Link: https://drive.google.com/file/d/1kFqTurgdSwTrOnIgaXFktPhVrvs_kQmW/view?usp=drive_link

## Group Member (Solo)
- Mark Raphael M. Daming

## How to run
Requires Windows, NASM and 64-bit MinGW-w64 gcc in PATH. In Command Prompt:

    build.bat
    accel.exe
    benchmark.exe

## Program output with correctness check
![Program output](screenshots/output.png)

## Execution time (assembly function only)
Average of 30 runs per size (each run is 1000 calls), using random inputs.

| Y | Average time (ns) | Time per car (ns) | Correctness |
|---|---|---|---|
| 10 | 15.4 | 1.54 | Passed |
| 100 | 153.6 | 1.54 | Passed |
| 1000 | 1541.3 | 1.54 | Passed |
| 10000 | 14555.7 | 1.46 | Passed |

![Benchmark output](screenshots/benchmark.png)

Test machine: Intel Core i5-11400H @ 2.70 GHz | Windows 11 Home Single Language |
gcc 13.2.0, NASM 2.16.01 

## Performance analysis
Execution time grows roughly linearly with Y: ten times more cars takes about ten times
longer, because the function processes one row at a time in a single loop. The cost is
about 1.5 ns per car, and even Y = 10000 averages only about 14.6 microseconds. The two
divss (division) instructions per row are likely the slowest part, although this was not
profiled separately. All results matched the C correctness check.
