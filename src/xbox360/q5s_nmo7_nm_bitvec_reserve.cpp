/* q5s nmo7: vector<bool>::reserve(n) (Swing_DLL.xex 0x8816FB48, /Oc).
 * When capacity() < n: allocate (n + 31) / 32 words, copy [begin, end) to the new storage, free the
 * old words, then set start = {q, 0} and end_of_storage = q + words.
 * Match notes (levers X/Y): iterators are a class with a user copy constructor (by hidden reference,
 * ld/std copies); operator- is a const member; the copy goes through an inline by-value wrapper whose
 * destination is a temporary It(q, 0), which reproduces the target's temporary slot reuse. */
#include "include/ts4/ts4.h"

struct Q5sNmo7BvIter : Ts4BitIt {
    Q5sNmo7BvIter() {}
    Q5sNmo7BvIter(const Q5sNmo7BvIter &o) : Ts4BitIt(o) {}
    Q5sNmo7BvIter(unsigned int *w, int b) { word = w; bit = b; }
    int operator-(const Q5sNmo7BvIter &b) const { return (int)(word - b.word) * 32 - b.bit + bit; }
};
struct Q5sNmo7BvVec {
    Q5sNmo7BvIter start;            /* +0x00 */
    Q5sNmo7BvIter finish;           /* +0x08 */
    unsigned int *end_of_storage;   /* +0x10 (allocator lives here too) */
    Q5sNmo7BvIter begin() const { return start; }
    Q5sNmo7BvIter end() const { return finish; }
    unsigned int capacity() const { return Q5sNmo7BvIter(end_of_storage, 0) - begin(); }
};

extern "C" Q5sNmo7BvIter ts4_bit_copy_88171960(Q5sNmo7BvIter first, Q5sNmo7BvIter last, Q5sNmo7BvIter dest);
extern "C" unsigned int *ts4_if_call_seq_u32_lbl_88D45B38_88162340(void *alloc, unsigned int n);
extern "C" void ts4_destroy_owned_object(void *p);
extern "C" void ts4_bitvec_reserve_8816FB48(Q5sNmo7BvVec *v, unsigned int n);

static inline Q5sNmo7BvIter q5s_nmo7_bv_copy(Q5sNmo7BvIter f, Q5sNmo7BvIter l, Q5sNmo7BvIter d)
{
    return ts4_bit_copy_88171960(f, l, d);
}

/* 0x8816FB48 */
void ts4_bitvec_reserve_8816FB48(Q5sNmo7BvVec *v, unsigned int n)
{
    if (v->capacity() < n) {
        unsigned int nw = (n + 31) >> 5;
        unsigned int *q = nw ? ts4_if_call_seq_u32_lbl_88D45B38_88162340(&v->end_of_storage, nw) : 0;
        v->finish = q5s_nmo7_bv_copy(v->begin(), v->end(), Q5sNmo7BvIter(q, 0));
        if (v->start.word)
            ts4_destroy_owned_object(v->start.word);
        v->start = Q5sNmo7BvIter(q, 0);
        v->end_of_storage = q + nw;
    }
}
