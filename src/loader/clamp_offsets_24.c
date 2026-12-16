/* Loader_DLL.xex. Each packed parameter contains an unsigned low X
   and a signed high Y. Preserve the low two bits of both offsets.
   The Y correction also depends on bit 2 of the absolute coordinate. */
#ifdef _MSC_VER
#define INLINE __forceinline
#else
#define INLINE inline
#endif

static INLINE void clamp_offsets(int *x, int *y, int origin, int limit, int margin)
{
    int oy = origin >> 16;
    int ox = origin & 65535;
    int dx = *x;
    int xmax = limit & 65535;
    int px = dx + ox;
    int dy = *y;
    int ymax = limit >> 16;
    int py = dy + oy;
    if (px < -margin - 3)
        *x = (dx & 3) - ox - margin;
    else if (px > xmax)
        *x = (dx & 3) - ox + xmax - 3;
    if (py < -margin - 3) {
        if (py & 4)
            *y = (dy & 3) - oy - margin - 4;
        else
            *y = (dy & 3) - oy - margin;
    } else if (py > ymax) {
        if (py & 4)
            *y = (dy & 3) - oy + ymax + 1;
        else
            *y = (dy & 3) - oy + ymax - 3;
    }
}

void fn_834E9C88(int *x, int *y, int origin, int limit)
{
    clamp_offsets(x, y, origin, limit, 112);
}

void fn_834E9D58(int *x, int *y, int origin, int limit)
{
    clamp_offsets(x, y, origin, limit, 56);
}
