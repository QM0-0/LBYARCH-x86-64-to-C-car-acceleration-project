#include <stdio.h>
#include <stdlib.h>

#include "acceleration.h"
#include "reference.h"

#ifdef _WIN32
#include <conio.h>
#endif

static void wait_for_key(void)
{
#ifdef _WIN32
    printf("\nPress any key to exit...");
    fflush(stdout);
    _getch();
#endif
}

int main(int argc, char *argv[])
{
    long long y;

    atexit(wait_for_key);

    if (argc > 1 && !freopen(argv[1], "r", stdin)) {
        fprintf(stderr, "Cannot open file: %s\n", argv[1]);
        return 1;
    }

    printf("Enter No. of Cars: ");
    if (scanf("%lld", &y) != 1 || y <= 0 || y > 10000000) {
        fprintf(stderr, "Invalid number of cars.\n");
        return 1;
    }

    size_t rows = (size_t)y;
    float *matrix = malloc(rows * 3 * sizeof *matrix);
    int *result = malloc(rows * sizeof *result);
    int *expected = malloc(rows * sizeof *expected);
    int status = 1;

    if (!matrix || !result || !expected) {
        fprintf(stderr, "Memory allocation failed.\n");
        goto cleanup;
    }

    printf("\nEnter Each Row as: (Vi, Vf, T)\n");
    for (size_t i = 0; i < rows; i++) {
        float *r = &matrix[i * 3];
        if (scanf(" %f , %f , %f", &r[0], &r[1], &r[2]) != 3 || !(r[2] > 0.0f)) {
            fprintf(stderr, "Invalid row %zu (T must be greater than 0).\n", i + 1);
            goto cleanup;
        }
    }

    compute_acceleration(matrix, result, rows);

    printf("\nAcceleration (m/s^2):\n");
    for (size_t i = 0; i < rows; i++)
        printf("Car %zu: %d\n", i + 1, result[i]);

    reference_acceleration(matrix, expected, rows);
    size_t bad = count_mismatches(result, expected, rows);

    printf("\nCorrectness Check (x86-64 vs C):\n");
    printf("%-6s %-8s %-8s %s\n", "Car", "x86-64", "C", "Status");
    for (size_t i = 0; i < rows; i++)
        printf("%-6zu %-8d %-8d %s\n", i + 1, result[i], expected[i],
               result[i] == expected[i] ? "OK" : "MISMATCH");
    printf("\nResult: %zu of %zu rows match: %s\n", rows - bad, rows, bad ? "FAILED" : "PASSED");
    status = bad ? 1 : 0;

cleanup:
    free(matrix);
    free(result);
    free(expected);
    return status;
}