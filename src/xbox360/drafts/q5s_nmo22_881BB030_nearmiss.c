/* nearmiss: 7 off (LTCG /Oc); nmo22 2026-12-03. 0x881BB030 ts4_r94_make_heap: make_heap over 0x10-byte
 * entries (sift-down helper 0x881BB128).
 * Residue: the walking pointer is biased by 0x84 instead of the target's 0x90 (addi r31,0x90 and
 * field offsets -0x10..0 vs ours -4..+0xc): the induction-variable base the compiler picks.
 * Tried: about 140 variants (work/q5/tmp_nm/nmo22/mh, this is e.c), perm_auto --targeted 225 candidates
 * (no gain).
 * check: work/q5/tmp_nm/nmo22/chk.sh <this> ts4_r94_make_heap_881BB030=0x881BB030 --flags /Oc */
typedef unsigned int u32;
typedef unsigned char u8;
#ifdef _MSC_VER
void *memcpy(void *dst, const void *src, u32 n);
#else
#include <string.h>
#endif
typedef struct Q5sNmo22MhKey { u32 k0, k1, k2; } Q5sNmo22MhKey;
typedef struct Q5sNmo22MhRec { char name[0x80]; u32 a, b; Q5sNmo22MhKey key; } Q5sNmo22MhRec;
typedef struct Q5sNmo22MhPred { u8 unused; } Q5sNmo22MhPred;
void fn_881BB128(Q5sNmo22MhRec *first, int hole, int bottom, const Q5sNmo22MhRec *val, Q5sNmo22MhPred pred);
static __inline void q5s_nmo22_mh_copy(Q5sNmo22MhRec *d, const Q5sNmo22MhRec *s)
{
    memcpy(d->name, s->name, 0x80);
    d->a = s->a; d->b = s->b; d->key.k0 = s->key.k0; d->key.k1 = s->key.k1; d->key.k2 = s->key.k2;
}
void ts4_r94_make_heap_881BB030(Q5sNmo22MhRec *first, Q5sNmo22MhRec *last, const Q5sNmo22MhPred *pred)
{
    int bottom = last - first;
    int hole = (bottom - 2) / 2;
    for (;;) {
        Q5sNmo22MhRec val;
        Q5sNmo22MhRec *src = &first[hole];
        q5s_nmo22_mh_copy(&val, src);
        fn_881BB128(first, hole, bottom, &val, *pred);
        if (hole == 0) break;
        --hole;
    }
}
