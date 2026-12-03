/* nmo30: 0x887CECA8 - fill the float (+0x4) of every 8-byte entry of the self-relative table at self->+0xa8
 * with a uniform [0,1) random value from the generator at self+0xe8 (xorshift word +0x4, LCG word +0x8,
 * multiplier 0x10DCD, scale 2^-32), counting each draw in the global lbl_88D49374.
 * LTCG, /Oc, context src/xbox360/pp1_pool_primer.c (last): the scale is the literal 2.3283064e-10f, which the
 * primed pool places at g_ts4_script_constants+0xdc, addressed as `addi base,0xf70; lfs 0xdc(base)`. Without
 * the primer it lands at __pool+0x420 (lis/lfs); an extern float read is not hoisted out of the loop, and a
 * hoisted local loads it before the multiplier constant (5 off). */
typedef unsigned int u32;
typedef struct Q5sNmo30RfRel {
    volatile int off;   /* -1 when empty; re-read for begin and end */
    u32 count;
} Q5sNmo30RfRel;
typedef struct Q5sNmo30RfEnt { u32 w0; float v; } Q5sNmo30RfEnt;
typedef struct Q5sNmo30RfRng { u32 w0; u32 xs; u32 lcg; } Q5sNmo30RfRng;
typedef struct Q5sNmo30RfObj {
    char pad0[0xa8];
    Q5sNmo30RfRel *tab;      /* +0xa8 */
    char padac[0xe8 - 0xac];
    Q5sNmo30RfRng rng;       /* +0xe8 */
} Q5sNmo30RfObj;
extern u32 lbl_88D49374;
static __inline char *q5s_nmo30_rf_begin(Q5sNmo30RfRel *h)
{
    int off = h->off;
    char *p = 0;
    if (off != -1) p = (char *)h + off;
    return p;
}
static __inline char *q5s_nmo30_rf_end(Q5sNmo30RfRel *h, u32 stride)
{
    int off = h->off;
    char *p = 0;
    if (off != -1) p = (char *)h + (h->count * stride + off);
    return p;
}
static __inline float q5s_nmo30_rf_next(Q5sNmo30RfRng *r)
{
    u32 x = r->xs;
    u32 l;
    lbl_88D49374++;
    x ^= x >> 15;
    l = r->lcg * 0x10DCD;
    r->lcg = l;
    x ^= x << 17;
    r->xs = x;
    return (float)(l ^ x) * 2.3283064e-10f;
}
void ts4_rng_fill_table_887CECA8(Q5sNmo30RfObj *o)
{
    Q5sNmo30RfEnt *it = (Q5sNmo30RfEnt *)q5s_nmo30_rf_begin(o->tab);
    Q5sNmo30RfEnt *end = (Q5sNmo30RfEnt *)q5s_nmo30_rf_end(o->tab, sizeof(Q5sNmo30RfEnt));
    for (; it != end; it++)
        it->v = q5s_nmo30_rf_next(&o->rng);
}
