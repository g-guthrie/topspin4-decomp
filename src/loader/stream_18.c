/* Message construction, smoothing and stream field operations. */
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned char u8;
typedef unsigned long ts4l_u32;
typedef struct Ts4lPayloadC { int a, b, c, d; float e; } Ts4lPayloadC;
extern float lbl_83000A00[];
#ifdef _MSC_VER
#define TS4L_NOINLINE __declspec(noinline)
#else
#define TS4L_NOINLINE
#endif

/* Message header initialiser: zero a 5-word header, then tag it with a type and id. */
typedef struct ts4l_hdr { int w[5]; } ts4l_hdr;
TS4L_NOINLINE static void ts4_set_u32_off0_83101088(void *m, int id)
{
    volatile ts4l_hdr *h = (volatile ts4l_hdr *)m;
    h->w[0] = 0; h->w[1] = 0; h->w[2] = 0; h->w[3] = 0; h->w[4] = 0;
    h->w[0] = 20; h->w[1] = id;
}
extern void *ts4l_call_seq_u32_off10_831010B0(void *m, void *buf, int n);

void fn_83101420(void *m, Ts4lPayloadC *buf, int a, int b, int c)
{
    ts4_set_u32_off0_83101088(m, 2015);
    ts4l_call_seq_u32_off10_831010B0(m, buf, 0x28);
    buf->a = a;
    buf->b = b;
    buf->c = c;
    buf->e = lbl_83000A00[0];
}

int fn_831A2C10(u16 *p, int f)
{
    u16 t = *p;
    if (t == 0x165)
        return 0x20;
    if (t == 1)
        return f ? 0x12 : 0x10;
    return p[8] + 0x12;
}

void fn_83452038(char *p, u32 v)
{
    (*(u8 **)(p + 8))[(*(int *)(p + 0x14))++] = (u8)(v >> 8);
    (*(u8 **)(p + 8))[(*(int *)(p + 0x14))++] = (u8)v;
}

u16 fn_8317E650(u32 x){ u16 n=0; while(x){ n++; x&=x-1; } return n; }
