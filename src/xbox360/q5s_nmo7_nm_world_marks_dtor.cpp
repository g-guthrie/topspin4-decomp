/* q5s nmo7: world mark-set destructor (Swing_DLL.xex 0x888D9898, LTCG /Oc).
 * Stores the vtable, erases the whole bit vector (+0x14) and the 12-byte record vector (+0x08), then frees the
 * bit words and the record buffer when non-null.
 * Match notes: take &self->bits and &self->recs into local pointers and call through them; naming self->bits
 * directly hoists the finish/start loads above the vtable store (10 off). The record erase is the inline
 * vector::erase copy loop (count = end() - last, 12-byte copies). Same class as 0x888CA3E0 (reset, open draft). */
#include "include/ts4/ts4.h"

struct Q5sNmo7RdIter : Ts4BitIt {
    Q5sNmo7RdIter() {}
    Q5sNmo7RdIter(const Q5sNmo7RdIter &o) : Ts4BitIt(o) {}
};
struct Q5sNmo7RdBits {
    Q5sNmo7RdIter start;   /* +0x00 */
    Q5sNmo7RdIter finish;  /* +0x08 */
    Q5sNmo7RdIter begin() const { return start; }
    Q5sNmo7RdIter end() const { return finish; }
};
struct Q5sNmo7RdRec { unsigned int a, b, c; };
struct Q5sNmo7RdVec {
    Q5sNmo7RdRec *first;   /* +0x00 */
    Q5sNmo7RdRec *last;    /* +0x04 */
    Q5sNmo7RdRec *cap;     /* +0x08 */
    Q5sNmo7RdRec *begin() { return first; }
    Q5sNmo7RdRec *end() { return last; }
    void erase(Q5sNmo7RdRec *f, Q5sNmo7RdRec *l)
    {
        Q5sNmo7RdRec *d = f;
        for (int n = (int)(end() - l); n > 0; --n)
            *d++ = *l++;
        last = d;
    }
};
struct Q5sNmo7RdOwner {
    const void *vtbl;
    char pad04[4];
    Q5sNmo7RdVec recs;        /* +0x08 */
    Q5sNmo7RdBits bits;       /* +0x14 */
    char pad24[0x3c - 0x24];
    unsigned char flags3c[8]; /* +0x3C */
    char pad44[4];
    unsigned int hash;        /* +0x48 */
    unsigned char b4c;        /* +0x4C */
    char pad4d[0xf8 - 0x4d];
    unsigned char bf8, bf9, bfa, bfb; /* +0xF8 */
};
extern "C" Q5sNmo7RdIter ts4_bitvec_erase_range_88170328(Q5sNmo7RdBits *v, Q5sNmo7RdIter first, Q5sNmo7RdIter last);
extern "C" void ts4_destroy_owned_object(void *p);
extern "C" const char lbl_880DB2A0[];
extern "C" void ts4_world_marks_dtor_888D9898(Q5sNmo7RdOwner *self);

/* 0x888D9898: destructor body - clear the mark bits and records, then free both buffers (member dtors). */
void ts4_world_marks_dtor_888D9898(Q5sNmo7RdOwner *self)
{
    self->vtbl = lbl_880DB2A0;
    Q5sNmo7RdBits *b = &self->bits;
    ts4_bitvec_erase_range_88170328(b, b->begin(), b->end());
    Q5sNmo7RdVec *v = &self->recs;
    v->erase(v->begin(), v->end());
    if (b->start.word) ts4_destroy_owned_object(b->start.word);
    if (v->first) ts4_destroy_owned_object(v->first);
}
