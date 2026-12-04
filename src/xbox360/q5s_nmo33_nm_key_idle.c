/* Swing_DLL.xex 0x887F1920 (0x10c, LTCG /Oc): idle flourish. With a 1-in-12 roll of the global xorshift/LCG
 * generator (as ts4_rng_global_below_888C0528) and the current id (sub +0xc, else engine +0x27c) equal to the
 * default key, pass the alternate then the default key entry to vt slot 0x40.
 * Lever: vt cached in a local before each fn_887F0CA0 call (vt load before the bl).
 * Check: fn_check_ltcg.py <this> ts4_ki_idle_887F1920=0x887F1920 --flags /Oc */
typedef unsigned int u32;
typedef unsigned char u8;
typedef unsigned long long u64;
typedef struct Q5sNmo33KiRng { u32 pad_00; u32 xs; u32 lcg; } Q5sNmo33KiRng;
typedef struct Q5sNmo33KiEng { u8 pad[0x228]; Q5sNmo33KiRng rng; u8 pad2[0x27c - 0x234]; u32 id; } Q5sNmo33KiEng;
typedef struct Q5sNmo33KiSub { char pad[0xc]; u32 id; } Q5sNmo33KiSub;
typedef struct Q5sNmo33KiVt { void *s[16]; void (*s40)(void *, void *); } Q5sNmo33KiVt;
typedef struct Q5sNmo33KiObj { Q5sNmo33KiVt *vt; char pad[0xe0 - 4]; Q5sNmo33KiSub *sub; } Q5sNmo33KiObj;
extern Q5sNmo33KiEng *lbl_88D45B1C;
extern u32 lbl_88C6C014;
extern u32 lbl_88C6C05C;
extern void *fn_887F0CA0(void *, const u32 *);
static __inline u32 q5s_nmo33_ki_below(u32 n)
{
    Q5sNmo33KiRng *r = &lbl_88D45B1C->rng;
    u32 x, l;
    if (n != 0) {
        x = r->xs;
        x ^= x >> 15;
        l = r->lcg * 0x10DCD;
        r->lcg = l;
        x ^= x << 17;
        r->xs = x;
        return (u32)((u64)(l ^ x) % (u64)n);
    }
    return 0;
}
static __inline u32 q5s_nmo33_ki_cur(Q5sNmo33KiObj *o)
{
    return o->sub ? o->sub->id : lbl_88D45B1C->id;
}
void ts4_ki_idle_887F1920(Q5sNmo33KiObj *self)
{
    if (q5s_nmo33_ki_below(12) == 0 && q5s_nmo33_ki_cur(self) == lbl_88C6C014) {
        Q5sNmo33KiVt *vt = self->vt;
        vt->s40(self, fn_887F0CA0(self, &lbl_88C6C05C));
        vt = self->vt;
        vt->s40(self, fn_887F0CA0(self, &lbl_88C6C014));
    }
}
