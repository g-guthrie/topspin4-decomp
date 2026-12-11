/* 0x881AD260: zero-initialise a 0x294-byte state record (called once from ts4_loop_get_u32_off4_8884CD98): memset the 0x100-byte
 * buffer, zero the scalar fields, the sub-record at +0x118 (15 words + two 0x20-byte arrays), the byte/word
 * groups and the 0x80/0x10-byte buffers. Field meanings unknown; layout is from the store offsets.
 * LTCG route, /Oc. Word stores must be written out (a loop compiles to mtctr/stwu). */
typedef unsigned int u32;
typedef unsigned char u8;
extern void *ts4_memset(void *dst, int c, u32 n);
typedef struct Q5sNmo17RsSub {
    u32 w[15];     /* +0x00 .. +0x38 */
    u8 a[0x20];    /* +0x3C */
    u8 b[0x20];    /* +0x5C */
} Q5sNmo17RsSub;   /* 0x7C */
typedef struct Q5sNmo17RsObj {
    u8 buf[0x100];       /* +0x000 */
    u32 w100[6];         /* +0x100 */
    Q5sNmo17RsSub sub;   /* +0x118 */
    u8 b194[3];          /* +0x194 */
    u32 w198[18];        /* +0x198 */
    u8 buf1e0[0x80];     /* +0x1E0 */
    u8 buf260[0x10];     /* +0x260 */
    u32 w270[5];         /* +0x270 */
    u8 b284[3];          /* +0x284 */
    u32 w288[3];         /* +0x288 */
} Q5sNmo17RsObj;
#ifndef _MSC_VER
#define __forceinline inline
#endif
static __forceinline void q5s_nmo17_rs_sub_reset(Q5sNmo17RsSub *s)
{
    s->w[0] = 0;
    s->w[1] = 0;
    s->w[2] = 0;
    s->w[3] = 0;
    s->w[4] = 0;
    s->w[5] = 0;
    s->w[6] = 0;
    s->w[7] = 0;
    s->w[8] = 0;
    s->w[9] = 0;
    s->w[10] = 0;
    s->w[11] = 0;
    s->w[12] = 0;
    s->w[13] = 0;
    s->w[14] = 0;
    ts4_memset(s->a, 0, sizeof(s->a));
    ts4_memset(s->b, 0, sizeof(s->b));
}
void ts4_state_reset_881AD260(Q5sNmo17RsObj *o)
{
    ts4_memset(o->buf, 0, sizeof(o->buf));
    o->w100[0] = 0;
    o->w100[1] = 0;
    o->w100[2] = 0;
    o->w100[3] = 0;
    o->w100[4] = 0;
    o->w100[5] = 0;
    q5s_nmo17_rs_sub_reset(&o->sub);
    o->b194[0] = 0;
    o->b194[1] = 0;
    o->b194[2] = 0;
    o->w198[0] = 0;
    o->w198[1] = 0;
    o->w198[2] = 0;
    o->w198[3] = 0;
    o->w198[4] = 0;
    o->w198[5] = 0;
    o->w198[6] = 0;
    o->w198[7] = 0;
    o->w198[8] = 0;
    o->w198[9] = 0;
    o->w198[10] = 0;
    o->w198[11] = 0;
    o->w198[12] = 0;
    o->w198[13] = 0;
    o->w198[14] = 0;
    o->w198[15] = 0;
    o->w198[16] = 0;
    o->w198[17] = 0;
    ts4_memset(o->buf1e0, 0, sizeof(o->buf1e0));
    ts4_memset(o->buf260, 0, sizeof(o->buf260));
    o->w270[0] = 0;
    o->w270[1] = 0;
    o->w270[2] = 0;
    o->w270[3] = 0;
    o->w270[4] = 0;
    o->b284[0] = 0;
    o->b284[1] = 0;
    o->b284[2] = 0;
    o->w288[0] = 0;
    o->w288[1] = 0;
    o->w288[2] = 0;
}
