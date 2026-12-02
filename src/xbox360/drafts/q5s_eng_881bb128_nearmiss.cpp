/* nmo6 2026-12-02: name copy ctor as memcpy(this,&o,sizeof), via a char* local, as *this = o, memcpy(text,&o,0x80); flags /Ot, /Oc /Ob1, /Oc /Oy-: all still 3 off (li r5/mr r4/addi r3 order); /O1 and /Os give an out-of-line shape (102 off). */
/* nearmiss: 3 off; the memcpy of the by-value temporary's name (push_heap argument) schedules its
   arguments li r5 / mr r4 / addi r3 where the target has addi r3 / li r5 / mr r4. Tried: user copy
   ctor on the record (memcpy + words, member-init list, size/source locals, *this = o), a name
   member class with its own copy ctor (this version; implicit record copy), explicit temporary with
   a const-reference callee, const-reference value parameter, no /Oc, plain route (40 off),
   perm_auto --targeted 240 s (141 candidates, no gain).
   Check: fn_check_ltcg.py <src> ts4_namerec_adjust_heap_881BB128=0x881BB128 --flags /Oc
   --include ts4_namerec_push_heap_881BB2C8 --context src/xbox360/q5s_eng_name_heap.cpp
   --context src/xbox360/pp1_pool_primer.c */
/* eng r10: 0x881BB128 std::__adjust_heap over the 0x94-byte named records of q5s_eng_name_heap.cpp
   {char name[0x80]; u32 x80, x84; key {lo, mid, hi}} ordered by key (hi, mid, lo; unsigned). The
   value arrives by hidden reference and is copied to a temporary for the push_heap call. */
typedef unsigned int u32;
#ifdef _MSC_VER
extern "C" void *memcpy(void *, const void *, unsigned int);
#pragma function(memcpy)
#else
#include <string.h>
#endif

struct Q5sEngNahKey {
    u32 lo;  /* +0x88 */
    u32 mid; /* +0x8C */
    u32 hi;  /* +0x90 */
};

struct Q5sEngNahName {
    char text[0x80];
    Q5sEngNahName(const Q5sEngNahName &o) { memcpy(text, o.text, sizeof(text)); }
    Q5sEngNahName &operator=(const Q5sEngNahName &o) { memcpy(text, o.text, sizeof(text)); return *this; }
};

struct Q5sEngNahRec {
    Q5sEngNahName name;
    u32 x80;
    u32 x84;
    Q5sEngNahKey key;
};

static inline bool operator<(const Q5sEngNahKey &a, const Q5sEngNahKey &b)
{
    if (a.hi < b.hi) return true;
    if (a.hi == b.hi) {
        if (b.mid > a.mid) return true;
        if (a.mid == b.mid) return a.lo < b.lo;
    }
    return false;
}

extern "C" void ts4_namerec_push_heap_881BB2C8(Q5sEngNahRec *first, int hole, int top, Q5sEngNahRec value);

extern "C" void ts4_namerec_adjust_heap_881BB128(Q5sEngNahRec *first, int hole, int len, Q5sEngNahRec value)
{
    int top = hole;
    int second = 2 * hole + 2;
    while (second < len) {
        if (first[second].key < first[second - 1].key)
            second--;
        first[hole] = first[second];
        hole = second;
        second = 2 * (second + 1);
    }
    if (second == len) {
        first[hole] = first[second - 1];
        hole = second - 1;
    }
    ts4_namerec_push_heap_881BB2C8(first, hole, top, value);
}
