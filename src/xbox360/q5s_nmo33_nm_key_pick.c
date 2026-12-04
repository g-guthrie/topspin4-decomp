/* Swing_DLL.xex 0x887F0EE8 (0x168, LTCG /Oc): pick a random key from the u32 vector at +0xe8 (global xorshift/LCG
 * generator, as ts4_rng_global_below_888C0528). If it differs from the last pick (+0xf4) and is in range, resolve it:
 * entries with a link (off != -1) go to vt 0x48 (e, 0) then vt 0x4c; otherwise the entry and, for pick != 0, entry 0
 * go to vt 0x40. Stores the pick in +0xf4.
 * Lever: the element address goes through an inline at() on &self->keys (not the cached vec pointer), which gives
 * the late-CSE clrrwi copy of begin and the end-first size() load order (58 off otherwise).
 * Check: fn_check_ltcg.py <this> ts4_kp_pick_887F0EE8=0x887F0EE8 --flags /Oc */
typedef unsigned int u32;
typedef unsigned char u8;
typedef unsigned long long u64;
typedef struct Q5sNmo33KpRng { u32 pad_00; u32 xs; u32 lcg; } Q5sNmo33KpRng;
typedef struct Q5sNmo33KpEng { u8 pad[0x228]; Q5sNmo33KpRng rng; } Q5sNmo33KpEng;
typedef struct Q5sNmo33KpEnt { int off; } Q5sNmo33KpEnt;
typedef struct Q5sNmo33KpVt { void *s[16]; void (*s40)(void *, Q5sNmo33KpEnt *); void *s44; void (*s48)(void *, Q5sNmo33KpEnt *, int); void (*s4c)(void *); } Q5sNmo33KpVt;
typedef struct Q5sNmo33KpVec { u32 *b; u32 *e; } Q5sNmo33KpVec;
typedef struct Q5sNmo33KpObj { Q5sNmo33KpVt *vt; char pad[0xe8 - 4]; Q5sNmo33KpVec keys; u32 pad_f0; int last; } Q5sNmo33KpObj;
extern Q5sNmo33KpEng *lbl_88D45B1C;
extern Q5sNmo33KpEnt *fn_887F0CA0(void *, const u32 *);
static __inline u32 q5s_nmo33_kp_below(u32 n)
{
    Q5sNmo33KpRng *r = &lbl_88D45B1C->rng;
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
static __inline int q5s_nmo33_kp_size(Q5sNmo33KpVec *v)
{
    return v->e - v->b;
}
static __inline u32 *q5s_nmo33_kp_at(Q5sNmo33KpVec *v, int i)
{
    return &v->b[i];
}
void ts4_kp_pick_887F0EE8(Q5sNmo33KpObj *self)
{
    Q5sNmo33KpVec *v = &self->keys;
    int pick = q5s_nmo33_kp_below(q5s_nmo33_kp_size(v));
    Q5sNmo33KpEnt *e;
    if (self->last == pick)
        return;
    if (pick >= q5s_nmo33_kp_size(v))
        return;
    e = fn_887F0CA0(self, q5s_nmo33_kp_at(&self->keys, pick));
    if (e) {
        if (e->off != -1) {
            self->vt->s48(self, e, 0);
            self->vt->s4c(self);
        } else {
            Q5sNmo33KpVt *vt = self->vt;
            vt->s40(self, fn_887F0CA0(self, &v->b[pick]));
            if (pick != 0) {
                vt = self->vt;
                vt->s40(self, fn_887F0CA0(self, v->b));
            }
        }
    }
    self->last = pick;
}
