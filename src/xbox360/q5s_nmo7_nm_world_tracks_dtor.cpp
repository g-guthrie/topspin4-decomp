/* q5s nmo7: world track-set destructor (Swing_DLL.xex 0x888D9500, LTCG /Oc).
 * Derived vtable lbl_880DB2B4 -> body clears bit vectors +0x30/+0x58/+0x1C/+0x44/+0x80/+0x6C (vector<bool>
 * erase(begin, end)) and the Vec3 vectors +0x94/+0xA0 (last = copy(end, last, first)); member destructors then
 * free +0xB8 .. +0x08 when non-null, and the inlined base destructor stores lbl_880DB2A4.
 * Match notes: take each member's address into a local pointer before its erase and free through it (the target
 * keeps r23..r30 = member addresses); same pattern as 0x888D9898. */
#include "include/ts4/ts4.h"

struct Q5sNmo7DmIter : Ts4BitIt {
    Q5sNmo7DmIter() {}
    Q5sNmo7DmIter(const Q5sNmo7DmIter &o) : Ts4BitIt(o) {}
};
struct Q5sNmo7DmBits {
    Q5sNmo7DmIter start;            /* +0x00 */
    Q5sNmo7DmIter finish;           /* +0x08 */
    unsigned int *end_of_storage;   /* +0x10 */
    Q5sNmo7DmIter begin() const { return start; }
    Q5sNmo7DmIter end() const { return finish; }
};
struct Q5sNmo7DmV3 { float x, y, z; };
extern "C" Q5sNmo7DmV3 *ts4_copy_vec3_range_8816B0F8(Q5sNmo7DmV3 *first, Q5sNmo7DmV3 *last, Q5sNmo7DmV3 *dst);
struct Q5sNmo7DmV3Vec {
    Q5sNmo7DmV3 *first, *last, *cap;
    Q5sNmo7DmV3 *begin() { return first; }
    Q5sNmo7DmV3 *end() { return last; }
    void erase(Q5sNmo7DmV3 *f, Q5sNmo7DmV3 *l) { last = ts4_copy_vec3_range_8816B0F8(l, last, f); }
};
struct Q5sNmo7DmPVec { void *first, *last, *cap; };
struct Q5sNmo7DmOwner {
    const void *vtbl;          /* +0x00 */
    char pad04[4];
    Q5sNmo7DmPVec v08;         /* +0x08 */
    char pad14[8];
    Q5sNmo7DmBits b1c;         /* +0x1C */
    Q5sNmo7DmBits b30;         /* +0x30 */
    Q5sNmo7DmBits b44;         /* +0x44 */
    Q5sNmo7DmBits b58;         /* +0x58 */
    Q5sNmo7DmBits b6c;         /* +0x6C */
    Q5sNmo7DmBits b80;         /* +0x80 */
    Q5sNmo7DmV3Vec v94;        /* +0x94 */
    Q5sNmo7DmV3Vec va0;        /* +0xA0 */
    Q5sNmo7DmPVec vac;         /* +0xAC */
    Q5sNmo7DmPVec vb8;         /* +0xB8 */
};
extern "C" Q5sNmo7DmIter ts4_bitvec_erase_range_88170328(Q5sNmo7DmBits *v, Q5sNmo7DmIter first, Q5sNmo7DmIter last);
extern "C" void ts4_destroy_owned_object(void *p);
extern "C" const char lbl_880DB2A4[];
extern "C" const char lbl_880DB2B4[];
extern "C" void ts4_world_tracks_dtor_888D9500(Q5sNmo7DmOwner *self);

/* 0x888D9500: clear six bit vectors and two Vec3 vectors, free every buffer (member dtors, reverse order),
 * then the base-class vtable store. */
void ts4_world_tracks_dtor_888D9500(Q5sNmo7DmOwner *self)
{
    self->vtbl = lbl_880DB2B4;
    Q5sNmo7DmBits *b30 = &self->b30;
    ts4_bitvec_erase_range_88170328(b30, b30->begin(), b30->end());
    Q5sNmo7DmBits *b58 = &self->b58;
    ts4_bitvec_erase_range_88170328(b58, b58->begin(), b58->end());
    Q5sNmo7DmBits *b1c = &self->b1c;
    ts4_bitvec_erase_range_88170328(b1c, b1c->begin(), b1c->end());
    Q5sNmo7DmBits *b44 = &self->b44;
    ts4_bitvec_erase_range_88170328(b44, b44->begin(), b44->end());
    Q5sNmo7DmBits *b80 = &self->b80;
    ts4_bitvec_erase_range_88170328(b80, b80->begin(), b80->end());
    Q5sNmo7DmBits *b6c = &self->b6c;
    ts4_bitvec_erase_range_88170328(b6c, b6c->begin(), b6c->end());
    Q5sNmo7DmV3Vec *v94 = &self->v94;
    v94->erase(v94->begin(), v94->end());
    Q5sNmo7DmV3Vec *va0 = &self->va0;
    va0->erase(va0->begin(), va0->end());
    if (self->vb8.first) ts4_destroy_owned_object(self->vb8.first);
    if (self->vac.first) ts4_destroy_owned_object(self->vac.first);
    if (va0->first) ts4_destroy_owned_object(va0->first);
    if (v94->first) ts4_destroy_owned_object(v94->first);
    if (b80->start.word) ts4_destroy_owned_object(b80->start.word);
    if (b6c->start.word) ts4_destroy_owned_object(b6c->start.word);
    if (b58->start.word) ts4_destroy_owned_object(b58->start.word);
    if (b44->start.word) ts4_destroy_owned_object(b44->start.word);
    if (b30->start.word) ts4_destroy_owned_object(b30->start.word);
    if (b1c->start.word) ts4_destroy_owned_object(b1c->start.word);
    if (self->v08.first) ts4_destroy_owned_object(self->v08.first);
    self->vtbl = lbl_880DB2A4;
}
