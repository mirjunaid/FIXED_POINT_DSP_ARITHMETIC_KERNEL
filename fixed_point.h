/*
 * fixed_point.h
 * Created On: sep-24-26
 * Author: Junaid
 */

#ifndef FIXED_POINT_H
#define FIXED_POINT_H

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

typedef int32_t q16_t;

#define Q16_SHIFT 16
#define Q16_ONE   (1 << Q16_SHIFT)

/* Conversions */
q16_t float_to_q16(float f);
float q16_to_float(q16_t q);
q16_t int_to_q16(int32_t i);
int32_t q16_to_int(q16_t q);

/* Arithmetic */
q16_t q16_add(q16_t a, q16_t b);
q16_t q16_sub(q16_t a, q16_t b);
q16_t q16_mul(q16_t a, q16_t b);
q16_t q16_div(q16_t a, q16_t b);

/* DSP Kernel: Exponential Moving Average */
q16_t q16_ema_filter(q16_t current_sample, q16_t prev_output, q16_t alpha);

#endif /* FIXED_POINT_H */

