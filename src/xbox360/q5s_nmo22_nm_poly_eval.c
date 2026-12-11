/* 0x881C95E8: evaluate the polynomial c[0] + c[1]*x + ... + c[n]*x^n by
 * Horner's rule. Counting the parameter n down (not a separate index
 * local) gives the target's unrolled-loop trip-count arithmetic. */
float ts4_poly_eval_881C95E8(const float *c, int n, float x)
{
    float r = c[n];
    while (--n >= 0)
        r = r * x + c[n];
    return r;
}
