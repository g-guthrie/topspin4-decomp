/* q5s nmo6: vector<bool>::erase(first, last) (Swing_DLL.xex 0x88170328, LTCG /Oc).
 * finish = copy(last, finish, first); returns first (hidden return pointer r3).
 * Match notes: the iterators are a class with a user copy constructor (copying the 8-byte base, so one ld/std),
 * passed and returned by value; MSVC then passes them by hidden reference and builds the three argument copies
 * (last, finish, first) on the stack before the call, loads first. The result goes through a named local. */
#include "include/ts4/ts4.h"

struct Q5sNmo6BitIter : Ts4BitIt {
    Q5sNmo6BitIter() {}
    Q5sNmo6BitIter(const Q5sNmo6BitIter &o) : Ts4BitIt(o) {}
};
struct Q5sNmo6BitVec {
    Q5sNmo6BitIter start;    /* +0x00 */
    Q5sNmo6BitIter finish;   /* +0x08 */
};

/* copy(first, last, dest) over bits; returns dest + (last - first). */
extern "C" Q5sNmo6BitIter ts4_bit_copy_88171960(Q5sNmo6BitIter first, Q5sNmo6BitIter last, Q5sNmo6BitIter dest);

/* 0x88170328 */
extern "C" Q5sNmo6BitIter ts4_bitvec_erase_range_88170328(Q5sNmo6BitVec *v, Q5sNmo6BitIter first, Q5sNmo6BitIter last)
{
    Q5sNmo6BitIter n = ts4_bit_copy_88171960(last, v->finish, first);
    v->finish = n;
    return first;
}
