/* nearmiss (nmo7 2026-12-02): 9 off (LTCG /Oc). Same size 0xd8; the only diff is the hash constant 0xA6A1B2AE:
 * the target materialises lis r10 after `stw r10,4(r8)` (recs.last = d) and li 0/li 1, with the hash in r10/r8;
 * ours hoists lis r7 above the stw (r7/r6). The erase-range prefix, the recs erase loop and every store match.
 * levers that got here: a 4-byte pad so hash is at +0x48; eight explicit flags3c stores (a loop becomes a ctr
 * loop / memset is worse); `Vec *v = &self->recs; v->erase(v->begin(), v->end());` through a local pointer
 * drops an extra `mr r7,r11` (self->recs.erase(...) directly is 36 off, size 0xdc).
 * tried without change for the hash: inline clear() members (bits.clear()/recs.clear(), any mix), signed/unsigned/int-cast literal, named local, static const, inline setter,
 * hash stored first, bool fields, explicit erase bodies (copy helper, STLport-style copy + destroy loop,
 * ++d/++l orders, end() copy), erase returning f or void. volatile local is worse (23).
 * check: TS4_MATCHING_DIR=work/matching-b215 python3 tools/fn_check_ltcg.py <this> ts4_world_reset_marks_888CA3E0=0x888CA3E0 --flags /Oc --context src/xbox360/pp1_pool_primer.c */
#include "include/ts4/ts4.h"

struct Q5sNmo7RbIter : Ts4BitIt {
    Q5sNmo7RbIter() {}
    Q5sNmo7RbIter(const Q5sNmo7RbIter &o) : Ts4BitIt(o) {}
};
struct Q5sNmo7RbBits {
    Q5sNmo7RbIter start;   /* +0x00 */
    Q5sNmo7RbIter finish;  /* +0x08 */
    Q5sNmo7RbIter begin() const { return start; }
    Q5sNmo7RbIter end() const { return finish; }
};
struct Q5sNmo7RbRec { unsigned int a, b, c; };
struct Q5sNmo7RbVec {
    Q5sNmo7RbRec *first;   /* +0x00 */
    Q5sNmo7RbRec *last;    /* +0x04 */
    Q5sNmo7RbRec *cap;     /* +0x08 */
    Q5sNmo7RbRec *begin() { return first; }
    Q5sNmo7RbRec *end() { return last; }
    void erase(Q5sNmo7RbRec *f, Q5sNmo7RbRec *l)
    {
        Q5sNmo7RbRec *d = f;
        for (int n = (int)(end() - l); n > 0; --n)
            *d++ = *l++;
        last = d;
    }
};
struct Q5sNmo7RbOwner {
    char pad00[8];
    Q5sNmo7RbVec recs;        /* +0x08 */
    Q5sNmo7RbBits bits;       /* +0x14 */
    char pad24[0x3c - 0x24];
    unsigned char flags3c[8]; /* +0x3C */
    char pad44[4];
    unsigned int hash;        /* +0x48 */
    unsigned char b4c;        /* +0x4C */
    char pad4d[0xf8 - 0x4d];
    unsigned char bf8, bf9, bfa, bfb; /* +0xF8 */
};
extern "C" Q5sNmo7RbIter ts4_bitvec_erase_range_88170328(Q5sNmo7RbBits *v, Q5sNmo7RbIter first, Q5sNmo7RbIter last);
extern "C" void ts4_world_reset_marks_888CA3E0(Q5sNmo7RbOwner *self);

/* 0x888CA3E0: clear the mark bits and records, reset the flag bytes and the hash. */
void ts4_world_reset_marks_888CA3E0(Q5sNmo7RbOwner *self)
{
    ts4_bitvec_erase_range_88170328(&self->bits, self->bits.begin(), self->bits.end());
    Q5sNmo7RbVec *v = &self->recs;
    v->erase(v->begin(), v->end());
    self->bf9 = 0;
    self->bf8 = 1;
    self->b4c = 1;
    self->flags3c[0] = 0; self->flags3c[1] = 0; self->flags3c[2] = 0; self->flags3c[3] = 0;
    self->flags3c[4] = 0; self->flags3c[5] = 0; self->flags3c[6] = 0; self->flags3c[7] = 0;
    self->bfb = 1;
    self->hash = 0xA6A1B2AEu;
}
