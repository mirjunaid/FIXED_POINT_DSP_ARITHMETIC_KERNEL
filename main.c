/*
 * main.c
 * Created on: sep-24-26
 * Author: Junaid
 */

#include "fixed_point.h"

int main(void)
{
    // Test conversion from float to Q16
    q16_t q = float_to_q16(12.7f);
    printf("The Q16 raw value is: %d\n", q);
    printf("The converted float is: %f\n\n", q16_to_float(q));

    // Test add (must convert inputs to q16_t first!)
    q16_t a = float_to_q16(3.75f);
    q16_t b = float_to_q16(1.25f);
    q16_t sum = q16_add(a, b);
    printf("The sum is: %f\n", q16_to_float(sum));

    // Test subtract
    q16_t sub1 = float_to_q16(10.5f);
    q16_t sub2 = float_to_q16(4.25f);
    q16_t diff = q16_sub(sub1, sub2);
    printf("The difference is: %f\n", q16_to_float(diff));

    // Test multiply
    q16_t m1 = float_to_q16(3.5f);
    q16_t m2 = float_to_q16(2.0f);
    q16_t product = q16_mul(m1, m2);
    printf("The product is: %f\n", q16_to_float(product));

    // Test divide
    q16_t d1 = float_to_q16(7.5f);
    q16_t d2 = float_to_q16(2.5f);
    q16_t quotient = q16_div(d1, d2);
    printf("The quotient is: %f\n", q16_to_float(quotient));

    // --- Test DSP Kernel: Exponential Moving Average (EMA) Filter ---
    printf("\n--- Testing Q16 EMA Filter ---\n");

    // Define alpha = 0.2 (Filter responsiveness)
    // 0.2 * 65536 = 13107
    q16_t alpha = float_to_q16(0.25f);
    
    // Initialize filter history with the first sample (e.g., 10.0)
    q16_t filtered_output = float_to_q16(10.0f);

    // Simulate a stream of raw sensor inputs (introducing a step change / noise)
    float raw_samples[] = {10.0f, 10.5f, 14.0f, 10.2f, 15.0f, 10.1f};
    int num_samples = sizeof(raw_samples) / sizeof(raw_samples[0]);

    for (int i = 0; i < num_samples; i++)
    {
        q16_t current_sample = float_to_q16(raw_samples[i]);
        
        // Run the filter update step
        filtered_output = q16_ema_filter(current_sample, filtered_output, alpha);

        printf("Sample %d: Raw = %.2f | Filtered Output = %.2f\n", 
               i, raw_samples[i], q16_to_float(filtered_output));
    }
    return 0;
}
