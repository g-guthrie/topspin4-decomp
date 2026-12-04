/* nearmiss (nmo3 2026-12-02): handle-table entry helpers around 0x8860A2A8 (matched in q5s_nmo3_nm_ent_table.c).
 * 0x8860A1F8 (next sibling, null-checked) 4 off (REG): the target is index-first
 * (lwz r9,ents; slwi r10,id,4; ldx r10,r10,r9); we emit base-first. In matched 0x8860A2A8, index-first appears only
 * because ents is a multi-use, loop-invariant value; single-use reads come out base-first in ~20 forms: array index,
 * pointer arithmetic, raw >>44 shift, int/u32 index, helper inline, C++ members (lever K flips add, not ldx),
 * regalloc_mutate search (287 candidates). Same blocker: 0x8860A370 (2 off), 0x8860A6C8, 0x8860A708, 0x8860A7E0.
 * 0x8860A620 / 0x8860A748 (count the chain from .lo / .child): best 7 off at the same size with
 * `for (c = first; c != NULL; n++) c = next(t, c);`; a plain while gives 6 off at size 0x60 (rotated loop);
 * regalloc_mutate search 293 candidates, no match.
 * 0x8860A168, 0x8860A238, 0x8860A308, 0x8860A3E8: still far off (24-32 instructions). Scratch:
 * work/q5/tmp_nm/nmo3/ent*.c, cnt_s.c. */
typedef unsigned int u32;
typedef unsigned char u8;
typedef unsigned long long u64;
typedef struct Q5sNmo3Ent { u64 next:20; u64 mid:20; u64 lo:20; u64 fa:2; u64 fb:2; u32 key; u32 child:27; u32 kind:5; } Q5sNmo3Ent;
typedef struct Q5sNmo3Tab { u8 pad0[0x2c]; Q5sNmo3Ent *ents; } Q5sNmo3Tab;
#define Q5S_NMO3_NULL_ID 0xFFFFF

u32 ts4_ent_next_8860A1F8(Q5sNmo3Tab *t, u32 id)
{
    if (id != Q5S_NMO3_NULL_ID) {
        u64 v = t->ents[id].next;
        return (u32)(v == Q5S_NMO3_NULL_ID ? Q5S_NMO3_NULL_ID : v);
    }
    return Q5S_NMO3_NULL_ID;
}
