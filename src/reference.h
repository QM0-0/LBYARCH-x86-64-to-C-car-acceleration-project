#ifndef REFERENCE_H
#define REFERENCE_H

#include <math.h>
#include <stddef.h>

/* C version of the computation, used only to check the assembly output. */
static void reference_acceleration(const float *m, int *out, size_t rows)
{
    for (size_t i = 0; i < rows; i++) {
        float vi = m[i * 3], vf = m[i * 3 + 1], t = m[i * 3 + 2];
        float a = (vf - vi) * 1000.0f / 3600.0f / t;
        out[i] = (int)lrintf(a);   /* round to nearest, like cvtss2si */
    }
}

/* Returns the number of rows where the two results differ. */
static size_t count_mismatches(const int *a, const int *b, size_t rows)
{
    size_t bad = 0;
    for (size_t i = 0; i < rows; i++)
        if (a[i] != b[i])
            bad++;
    return bad;
}

#endif
