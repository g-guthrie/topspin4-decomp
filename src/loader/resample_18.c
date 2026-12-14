/* Construct linear resampling taps using the default or tagged allocator.
   The last routine chooses the nearest of eight normalized levels. */
typedef struct Tap { int prev; float w0; int next; float w1; } Tap;
void *fn_833E0AB0(unsigned int size);
void *fn_8340D710(unsigned int size, unsigned int tag);

Tap *fn_83474E08(unsigned int total, unsigned int n, int wrap)
{
    Tap *t;
    float step;
    unsigned int i;
    t = (Tap *)fn_833E0AB0(n <= 0x0fffffff ? n << 4 : 0xffffffff);
    if (t) {
        step = (float)total / (float)n;
        for (i = 0; i < n; i++) {
            float pos = ((float)i + 0.5f) * step + 0.5f;
            int k = (int)pos;
            float frac = ((float)k + 1.0f) - pos;
            int prev, next;
            prev = k - 1;
            if (prev < 0)
                prev = wrap ? total - 1 : 0;
            next = k;
            if ((unsigned int)next >= total)
                next = wrap ? 0 : total - 1;
            t[i].w0 = frac;
            t[i].prev = prev;
            t[i].next = next;
            t[i].w1 = 1.0f - frac;
        }
    }
    return t;
}

Tap *fn_8342D188(unsigned int total, unsigned int n, int wrap)
{
    Tap *t;
    float step;
    unsigned int i;
    t = (Tap *)fn_8340D710(n << 4, 0x24810000);
    if (t) {
        step = (float)total / (float)n;
        for (i = 0; i < n; i++) {
            float pos = ((float)i + 0.5f) * step + 0.5f;
            int k = (int)pos;
            float frac = ((float)k + 1.0f) - pos;
            int prev, next;
            prev = k - 1;
            if (prev < 0)
                prev = wrap ? total - 1 : 0;
            next = k;
            if ((unsigned int)next >= total)
                next = wrap ? 0 : total - 1;
            t[i].w0 = frac;
            t[i].prev = prev;
            t[i].next = next;
            t[i].w1 = 1.0f - frac;
        }
    }
    return t;
}

int fn_83472050(const unsigned short *levels, float x)
{
    int best = 0, i;
    float d, bd = (x - (float)levels[0] * (1.0f / 65535.0f)) * (x - (float)levels[0] * (1.0f / 65535.0f));
    for (i = 1; i < 8; i++) {
        d = (x - (float)levels[i] * (1.0f / 65535.0f)) * (x - (float)levels[i] * (1.0f / 65535.0f));
        if (d < bd) {
            bd = d;
            best = i;
        }
    }
    return best;
}
