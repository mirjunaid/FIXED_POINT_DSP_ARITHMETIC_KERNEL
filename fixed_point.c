/*
 * fixed_point.c
 * Created On: sep-24-26
 * Author: Junaid
 */

#include "fixed_point.h"

// Convert Float to Q16
q16_t float_to_q16(float f)
{
	q16_t q_fixed = (int32_t)(f * 65536.0f);
	return q_fixed;
}

// Convert Q16 to float
float q16_to_float(q16_t q)
{
	float f = (float)(q / 65536.0f);
	return f;
}

// Convert int to Q16
q16_t int_to_q16(int32_t i)
{
	return (i << Q16_SHIFT);
}

// Convert Q16 to int
int32_t q16_to_int(q16_t q)
{
	return (q >> Q16_SHIFT);
}

/* Arithmetic */

// Add two Q16 types
q16_t q16_add(q16_t a, q16_t b)
{
	return a + b;
}

// Subtract two Q16 types
q16_t q16_sub(q16_t a, q16_t b)
{
	return a - b;
}

// Multiply two Q16 types
q16_t q16_mul(q16_t a, q16_t b)
{
	q16_t result = (int32_t)((((int64_t)a) * b) >> 16);
	return result;
}

// Divide two Q16 types
q16_t q16_div(q16_t a, q16_t b)
{
	q16_t result = (int32_t)(((((int64_t)a) << 16) / b));
	return result;
}

/* DSP Kernel: Exponential Moving Average */
q16_t q16_ema_filter(q16_t current_sample, q16_t prev_output, q16_t alpha)
{
	// Formula: y_t = prev_output + alpha * (current_sample - prev_output)
	
	q16_t diff = q16_sub(current_sample, prev_output);

	q16_t product = q16_mul(alpha, diff);

	q16_t result = q16_add(prev_output, product);

	return result;
}



