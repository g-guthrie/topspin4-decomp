/* nmo30: three notification conditions on the player context (same family as 0x887CDDE8 in
 * q5s_nmo30_nm_notif_count_mult10.cpp). Each reads entry d->idx of the self-relative 0x134-byte table at
 * d+0x35c (d = ctx->+0x2c), and on success fills out {+0x20, +0x18 idx, +0x1c 0, +0x14 first word of the
 * self-relative name of entry idx in the 16-byte table at d+0x220} and returns a code, else 0.
 * LTCG, /Oc, no context.
 * Codegen: C++ needed. The result is a 4-byte class with a constructor returned by value (hidden pointer
 * in r3); a C `Res *r` out-pointer schedules the code store too early (4 off, see
 * drafts/q5s_nmo30_887CDF50_nearmiss.c). The context pointer is a 4-byte handle struct with operator->;
 * calling its by-value getter again for the data pointer gives the `clrrwi` copy (0x887CF6A0). The
 * declaration pads set the commutative add order. */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo30NqStr { int off; int pad[3]; } Q5sNmo30NqStr;
typedef struct Q5sNmo30NqOut { char pad0[0x14]; u32 name; int idx; u32 zero; u32 n; } Q5sNmo30NqOut;
struct Q5sNmo30NqRes { u32 code; Q5sNmo30NqRes(u32 c) : code(c) {} };

/* ---- 0x887CDF50: current entry (d->idx at +0x324) is free and its count is above 6 ---- */
typedef struct Q5sNmo30NqEntA { char pad0[0x9c]; u32 busy; u32 n; char pada4[0x134 - 0xa4]; } Q5sNmo30NqEntA;
typedef struct Q5sNmo30NqDataA {
    char pad0[0x220];
    int str_off;        /* +0x220 */
    char pad224[0x324 - 0x224];
    int idx;            /* +0x324 */
    char pad328[0x35c - 0x328];
    int ent_off;        /* +0x35c */
} Q5sNmo30NqDataA;
typedef struct Q5sNmo30NqCtxA { char pad0[0x2c]; Q5sNmo30NqDataA *d; } Q5sNmo30NqCtxA;
static __inline Q5sNmo30NqEntA *q5s_nmo30_nq_ent_a(Q5sNmo30NqDataA *d, int i)
{
    int *p = &d->ent_off;
    return (Q5sNmo30NqEntA *)((char *)p + (i * (int)sizeof(Q5sNmo30NqEntA) + *p));
}
static __inline Q5sNmo30NqStr *q5s_nmo30_nq_str_a(Q5sNmo30NqDataA *d, int i)
{
    int *p = &d->str_off;
    return (Q5sNmo30NqStr *)((char *)p + (i * (int)sizeof(Q5sNmo30NqStr) + *p));
}
extern "C" Q5sNmo30NqRes ts4_notif_count_over6_887CDF50(Q5sNmo30NqCtxA *a, Q5sNmo30NqOut *out)
{
    int q5s_nmo30_pad0 = 0, q5s_nmo30_pad1 = 0, q5s_nmo30_pad2 = 0, q5s_nmo30_pad3 = 0;
    Q5sNmo30NqDataA *d = a->d;
    int i = d->idx;
    Q5sNmo30NqEntA *e = q5s_nmo30_nq_ent_a(d, i);
    u32 busy = e->busy;
    (void)q5s_nmo30_pad0; (void)q5s_nmo30_pad1; (void)q5s_nmo30_pad2; (void)q5s_nmo30_pad3;
    if (busy == 0) {
        u32 n = e->n;
        if (n > 6) {
            Q5sNmo30NqStr *s;
            out->n = n + 1;
            out->idx = i;
            out->zero = busy;
            s = q5s_nmo30_nq_str_a(a->d, i);
            out->name = *(u32 *)((char *)s + s->off);
            return Q5sNmo30NqRes(0xBE9F8502);
        }
    }
    return Q5sNmo30NqRes(0);
}

/* ---- 0x887CF6A0: flag +0x335 set, key +0x1d0 == 0xE981B5D1, count (+0x6c of entry d->idx at +0x318)
 * is even and at least 2 ---- */
typedef struct Q5sNmo30NqEntB { char pad0[0x6c]; u32 n; char pad70[0x134 - 0x70]; } Q5sNmo30NqEntB;
typedef struct Q5sNmo30NqDataB {
    char pad0[0x1d0];
    u32 key;            /* +0x1d0 */
    char pad1d4[0x220 - 0x1d4];
    int str_off;        /* +0x220 */
    char pad224[0x318 - 0x224];
    int idx;            /* +0x318 */
    char pad31c[0x335 - 0x31c];
    u8 on;              /* +0x335 */
    char pad336[0x35c - 0x336];
    int ent_off;        /* +0x35c */
} Q5sNmo30NqDataB;
struct Q5sNmo30NqHndB { Q5sNmo30NqDataB *p; Q5sNmo30NqDataB *operator->() const { return p; } };
typedef struct Q5sNmo30NqCtxB { char pad0[0x2c]; Q5sNmo30NqHndB d; } Q5sNmo30NqCtxB;
static __inline Q5sNmo30NqHndB q5s_nmo30_nq_h_b(Q5sNmo30NqCtxB *a) { return a->d; }
static __inline int q5s_nmo30_nq_ready_b(Q5sNmo30NqDataB *d) { return d->on && d->key == 0xE981B5D1; }
static __inline Q5sNmo30NqEntB *q5s_nmo30_nq_ent_b(Q5sNmo30NqDataB *d, int i)
{
    int *p = &d->ent_off;
    return (Q5sNmo30NqEntB *)((char *)p + (i * (int)sizeof(Q5sNmo30NqEntB) + *p));
}
static __inline Q5sNmo30NqStr *q5s_nmo30_nq_str_b(Q5sNmo30NqDataB *d, int i)
{
    int *p = &d->str_off;
    return (Q5sNmo30NqStr *)((char *)p + (i * (int)sizeof(Q5sNmo30NqStr) + *p));
}
extern "C" Q5sNmo30NqRes ts4_notif_even_count_887CF6A0(Q5sNmo30NqCtxB *a, Q5sNmo30NqOut *out)
{
    int q5s_nmo30_pad0 = 0, q5s_nmo30_pad1 = 0;
    (void)q5s_nmo30_pad0; (void)q5s_nmo30_pad1;
    if (q5s_nmo30_nq_ready_b(q5s_nmo30_nq_h_b(a).operator->())) {
        Q5sNmo30NqDataB *dd = q5s_nmo30_nq_h_b(a).operator->();
        int i = dd->idx;
        u32 n = q5s_nmo30_nq_ent_b(dd, i)->n;
        if (n >= 2) {
            u32 odd = n & 1;
            if (odd == 0) {
                Q5sNmo30NqStr *s;
                out->n = n;
                out->idx = i;
                out->zero = odd;
                s = q5s_nmo30_nq_str_b(a->d.p, i);
                out->name = *(u32 *)((char *)s + s->off);
                return Q5sNmo30NqRes(0x8BED68DC);
            }
        }
    }
    return Q5sNmo30NqRes(0);
}

/* ---- 0x887CDE98: flag +0x32e or +0x32d set, count (+0x3c of entry d->idx at +0x324) is a non-zero
 * multiple of 3. The flag test reads the handle once (int-returning inline on the getter result); the
 * second getter call after the `||` merge gives the target's real `lwz r11,0x2c(r4)` reload. ---- */
typedef struct Q5sNmo30NqEntC { char pad0[0x3c]; u32 n; char pad40[0x134 - 0x40]; } Q5sNmo30NqEntC;
typedef struct Q5sNmo30NqDataC {
    char pad0[0x220];
    int str_off;        /* +0x220 */
    char pad224[0x324 - 0x224];
    int idx;            /* +0x324 */
    char pad328[0x32d - 0x328];
    u8 b32d;            /* +0x32d */
    u8 b32e;            /* +0x32e */
    char pad32f[0x35c - 0x32f];
    int ent_off;        /* +0x35c */
} Q5sNmo30NqDataC;
struct Q5sNmo30NqHndC { Q5sNmo30NqDataC *p; Q5sNmo30NqDataC *operator->() const { return p; } };
typedef struct Q5sNmo30NqCtxC { char pad0[0x2c]; Q5sNmo30NqHndC d; } Q5sNmo30NqCtxC;
static __inline Q5sNmo30NqHndC q5s_nmo30_nq_h_c(Q5sNmo30NqCtxC *a) { return a->d; }
static __inline int q5s_nmo30_nq_ready_c(Q5sNmo30NqDataC *d) { return d->b32e || d->b32d; }
static __inline Q5sNmo30NqEntC *q5s_nmo30_nq_ent_c(Q5sNmo30NqDataC *d, int i)
{
    int *p = &d->ent_off;
    return (Q5sNmo30NqEntC *)((char *)p + (i * (int)sizeof(Q5sNmo30NqEntC) + *p));
}
static __inline Q5sNmo30NqStr *q5s_nmo30_nq_str_c(Q5sNmo30NqDataC *d, int i)
{
    int *p = &d->str_off;
    return (Q5sNmo30NqStr *)((char *)p + (i * (int)sizeof(Q5sNmo30NqStr) + *p));
}
extern "C" Q5sNmo30NqRes ts4_notif_count_mult3_887CDE98(Q5sNmo30NqCtxC *a, Q5sNmo30NqOut *out)
{
    if (q5s_nmo30_nq_ready_c(q5s_nmo30_nq_h_c(a).operator->())) {
        Q5sNmo30NqDataC *dd = q5s_nmo30_nq_h_c(a).operator->();
        int i = dd->idx;
        u32 n = q5s_nmo30_nq_ent_c(dd, i)->n;
        if (n >= 3 && n % 3 == 0) {
            Q5sNmo30NqStr *s;
            out->n = n;
            out->idx = i;
            out->zero = 0;
            s = q5s_nmo30_nq_str_c(a->d.p, i);
            out->name = *(u32 *)((char *)s + s->off);
            return Q5sNmo30NqRes(0x14B9C4B5);
        }
    }
    return Q5sNmo30NqRes(0);
}
