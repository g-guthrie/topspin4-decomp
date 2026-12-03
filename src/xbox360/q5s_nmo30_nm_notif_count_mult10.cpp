/* nmo30: 0x887CDDE8 - notification condition: when the context flag (+0x32a) is set and the current
 * entry's counter (+0x48 of entry d->idx(+0x318) in the self-relative 0x134-byte table at d+0x35c) is a
 * non-zero multiple of 10, fill out {+0x20 count, +0x18 idx, +0x1c 0, +0x14 first word of the self-relative
 * name of entry idx in the 16-byte table at d+0x220} and return code 0xB88AE8B7; else return 0.
 * LTCG, /Oc, no context.
 * Codegen: C++ needed. The result is a 4-byte class with a constructor, returned by value (hidden pointer
 * in r3, ctx in r4, out in r5); that puts the code store after the name loads. The context pointer (+0x2c)
 * is a 4-byte handle struct with operator->; calling the by-value getter twice (flag test, then the data
 * pointer) gives the target's `clrrwi r11,r11,0`. One declaration pad sets the add order. */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo30NcEnt { char pad0[0x48]; u32 n; char pad4c[0x134 - 0x4c]; } Q5sNmo30NcEnt;
typedef struct Q5sNmo30NcStr { int off; int pad[3]; } Q5sNmo30NcStr;
typedef struct Q5sNmo30NcData {
    char pad0[0x220];
    int str_off;        /* +0x220: self-relative 16-byte name table */
    char pad224[0x318 - 0x224];
    int idx;            /* +0x318 */
    char pad31c[0x32a - 0x31c];
    u8 on;              /* +0x32a */
    char pad32b[0x35c - 0x32b];
    int ent_off;        /* +0x35c: self-relative 0x134-byte entry table */
} Q5sNmo30NcData;
struct Q5sNmo30NcHnd { Q5sNmo30NcData *p; Q5sNmo30NcData *operator->() const { return p; } };
typedef struct Q5sNmo30NcCtx { char pad0[0x2c]; Q5sNmo30NcHnd d; } Q5sNmo30NcCtx;
typedef struct Q5sNmo30NcOut { char pad0[0x14]; u32 name; int idx; u32 zero; u32 n; } Q5sNmo30NcOut;
struct Q5sNmo30NcRes { u32 code; Q5sNmo30NcRes(u32 c) : code(c) {} };
static __inline Q5sNmo30NcHnd q5s_nmo30_nc_h(Q5sNmo30NcCtx *a) { return a->d; }
static __inline Q5sNmo30NcEnt *q5s_nmo30_nc_ent(Q5sNmo30NcData *d, int i)
{
    int *p = &d->ent_off;
    return (Q5sNmo30NcEnt *)((char *)p + (i * (int)sizeof(Q5sNmo30NcEnt) + *p));
}
static __inline Q5sNmo30NcStr *q5s_nmo30_nc_str(Q5sNmo30NcData *d, int i)
{
    int *p = &d->str_off;
    return (Q5sNmo30NcStr *)((char *)p + i * (int)sizeof(Q5sNmo30NcStr) + *p);
}
extern "C" Q5sNmo30NcRes ts4_notif_count_mult10_887CDDE8(Q5sNmo30NcCtx *a, Q5sNmo30NcOut *out)
{
    int q5s_nmo30_pad0 = 0;
    (void)q5s_nmo30_pad0;
    if (q5s_nmo30_nc_h(a)->on) {
        Q5sNmo30NcData *dd = q5s_nmo30_nc_h(a).operator->();
        int i = dd->idx;
        u32 n = q5s_nmo30_nc_ent(dd, i)->n;
        if (n >= 10 && n % 10 == 0) {
            Q5sNmo30NcStr *s;
            out->n = n;
            out->idx = i;
            out->zero = 0;
            s = q5s_nmo30_nc_str(a->d.p, i);
            out->name = *(u32 *)((char *)s + s->off);
            return Q5sNmo30NcRes(0xB88AE8B7);
        }
    }
    return Q5sNmo30NcRes(0);
}
