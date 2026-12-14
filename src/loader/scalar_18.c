/* Timing, scalar arithmetic, buffer and format helpers. */
typedef unsigned short u16;
typedef unsigned int u32;
#define W(p, o) (*(int *)((char *)(p) + (o)))
#define LL(p, o) (*(long long *)((char *)(p) + (o)))
extern void fn_8340BCE8(long long *);
static const float lbl_830009E0[668] = {1.0f};
typedef unsigned long ts4l_u32;
extern int fn_830C2B68(void *, void *, int);

void fn_832751B0(void *o)
{
    long long t;
    if (o != 0) {
        if (W(o, 0x4ffc) == 0) {
            fn_8340BCE8(&t);
            W(o, 0x4ffc) = 1;
            LL(o, 0x4fe8) = -t;
            LL(o, 0x4ff0) = t;
        }
    }
}

float fn_831DDA08(void *unused, int n, float x)
{
    unsigned m;
    float r;
    float one = lbl_830009E0[0];
    (void)unused;
    if (n >= 0)
        m = n;
    else
        m = -n;
    r = one;
    for (;;) {
        if (m & 1)
            r *= x;
        m >>= 1;
        if (!m)
            break;
        x *= x;
    }
    if (n < 0)
        r = one / r;
    return r;
}

void fn_830A6700(char *base, int size, int count, void (*dtor)(void *)) { char *p = base + size * count; int i = count - 1; for (; i >= 0; i--) { p -= size; dtor(p); } }

void fn_832686E8(char *p)
{
    u16 n = (u16)((((*(u16 *)(p + 0xe)) + 7) / 8) * *(u16 *)(p + 2));
    *(u16 *)(p + 0xc) = n;
    *(u32 *)(p + 8) = *(u32 *)(p + 4) * n;
}

void fn_830C2C60(void *p, short v)
{
    fn_830C2B68(p, &v, 2);
}

u32 fn_8341B6A0(u32 x) {
    u32 d = x - 0x36314C41u;
    if (d != 0) {
        if (d != 0x5df) return x;
        return 0x28280086;
    }
    return 0x0800004A;
}

void fn_83236318(unsigned char *p, unsigned int n)
{
    while (n--) {
        unsigned char t = p[0];
        p[0] = p[1];
        p[1] = t;
        p += 2;
    }
}

void fn_83326A40(ts4l_u32 base, ts4l_u32 n)
{
    ts4l_u32 c;
    ts4l_u32 p;
    ts4l_u32 t3;
    ts4l_u32 p5;
    ts4l_u32 m;
    m = n - 1;
    if ((int)m > 1) {
        c = ((m - 2) >> 1) + 1;
        p = base - 4;
        do {
            t3 = *(volatile ts4l_u32 *)(p + 4);
            *(volatile ts4l_u32 *)(p + 8) = (ts4l_u32)((int)(*(volatile ts4l_u32 *)(p + 12) + t3) >> 1);
            p5 = p + 8;
            p = p5;
        } while (--c != 0);
    }
    *(volatile ts4l_u32 *)((n << 2) + base - 4) = *(volatile ts4l_u32 *)(((n - 2) << 2) + base);
}
