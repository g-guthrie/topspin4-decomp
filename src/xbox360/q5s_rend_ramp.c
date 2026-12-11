/* Renderer scalar helpers (Pam Display renderer, Swing_DLL 0x886EBxxx). */

/* 0x886EBDA0: linear ramp. Returns `to` once t >= len, else from + (to - from) * t / len.
 * The quotient and the difference are written back through the parameters' addresses: that is the
 * form that gives the original's fdivs-before-fsubs order and fmadds (quotient, difference). */
float ts4_rend_ramp_886EBDA0(float t, float from, float to, float len)
{
    float *pt = &t;
    float *pto = &to;

    if (t >= len)
        return to;
    *pt = t / len;
    *pto = to - from;
    return *pt * *pto + from;
}
