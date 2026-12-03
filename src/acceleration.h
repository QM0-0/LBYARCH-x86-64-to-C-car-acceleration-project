#ifndef ACCELERATION_H
#define ACCELERATION_H

#include <stddef.h>

/* Implemented in acceleration.asm */
void compute_acceleration(const float *matrix, int *out, size_t rows);

#endif
