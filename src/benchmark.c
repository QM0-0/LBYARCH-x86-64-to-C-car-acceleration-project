/* Times ONLY the assembly function for Y = 10, 100, 1000, 10000. */
#ifndef _WIN32
#define _POSIX_C_SOURCE 199309L
#endif

#include <stdio.h>
#include <stdlib.h>

#ifdef _WIN32
#include <windows.h>
static double now_ns(void)
{
    LARGE_INTEGER f, c;
    QueryPerformanceFrequency(&f);
    QueryPerformanceCounter(&c);
    return (double)c.QuadPart * 1e9 / (double)f.QuadPart;
}
#else
#include <time.h>
static double now_ns(void)
{
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (double)ts.tv_sec * 1e9 + (double)ts.tv_nsec;
}
#endif

#include "acceleration.h"
#include "reference.h"

#define RUNS  30     /* timed runs that are averaged              */
#define CALLS 1000   /* calls per run, so small Y is measurable   */

static float random_float(float lo, float hi)
{
    return lo + (hi - lo) * ((float)rand() / (float)RAND_MAX);
}

int main(void)
{
    const size_t sizes[] = {10, 100, 1000, 10000};
    int failed = 0;

    srand(12345);   /* fixed seed: repeatable inputs */
    printf("Runs per size: %d, calls per run: %d\n\n", RUNS, CALLS);
    printf("%-8s %-16s %-16s %-16s %-12s %s\n",
           "Y", "Average (ns)", "Min (ns)", "Max (ns)", "ns per car", "Check");

    for (size_t s = 0; s < sizeof sizes / sizeof sizes[0]; s++) {
        size_t rows = sizes[s];
        float *m = malloc(rows * 3 * sizeof *m);
        int *out = malloc(rows * sizeof *out);
        int *ref = malloc(rows * sizeof *ref);
        if (!m || !out || !ref) {
            fprintf(stderr, "Memory allocation failed.\n");
            free(m);
            free(out);
            free(ref);
            return 1;
        }

        for (size_t i = 0; i < rows; i++) {
            m[i * 3]     = random_float(0.0f, 100.0f);    /* Vi */
            m[i * 3 + 1] = random_float(100.0f, 250.0f);  /* Vf */
            m[i * 3 + 2] = random_float(2.0f, 20.0f);     /* T  */
        }

        compute_acceleration(m, out, rows);   /* warm-up, not timed */

        double total = 0.0, lo = 0.0, hi = 0.0;
        for (int run = 0; run < RUNS; run++) {
            double start = now_ns();
            for (int c = 0; c < CALLS; c++)
                compute_acceleration(m, out, rows);
            double per_call = (now_ns() - start) / CALLS;

            total += per_call;
            if (run == 0 || per_call < lo) lo = per_call;
            if (run == 0 || per_call > hi) hi = per_call;
        }

        reference_acceleration(m, ref, rows);
        size_t bad = count_mismatches(out, ref, rows);
        failed |= bad != 0;

        double avg = total / RUNS;
        printf("%-8zu %-16.1f %-16.1f %-16.1f %-12.2f %s (%zu/%zu)\n",
               rows, avg, lo, hi, avg / (double)rows,
               bad ? "FAILED" : "PASSED", rows - bad, rows);

        free(m);
        free(out);
        free(ref);
    }
    return failed;
}
