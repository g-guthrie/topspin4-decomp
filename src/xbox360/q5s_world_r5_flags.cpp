/* World subsystem, round 5: per-record flag sweeps (C++, LTCG, /Oc). */
#include "include/ts4/ts4.h"

typedef unsigned int u32;
typedef unsigned char u8;

/* Self-relative {off, count} array header; end helpers are matched in d1_band1_offset_array_ptrs_8815E4D0.c. */
struct Q5R5RelHdr { int off; u32 count; };
extern "C" void *ts4_offset_array_end32_8815E4F8(Q5R5RelHdr *h);
extern "C" void *ts4_offset_array_end20_8815E520(Q5R5RelHdr *h);

/* 0x14-byte flag entry and 0x20-byte group record (offsets from 0x888C7890). */
struct Q5R5FlagEnt { char p0[0x10]; bool on; char p11[3]; };
struct Q5R5FlagGroup { Q5R5RelHdr items; char p8[4]; u32 id; char p10[4]; bool all_on; char p15[0xb]; };

/* 0x888C7890: for every group whose id matches and that has at most 16 entries, set each entry's flag from
 * bit i of a (zero) mask and store the AND of all flags in the group. The mask is a constant 0 here, so every
 * flag is cleared and all_on becomes false; the shift and AND survive in the target code. */
extern "C" void ts4_world_flag_groups_clear(Q5R5RelHdr *a, u32 id)
{
    u32 mask = 0;
    Q5R5FlagGroup *o = 0;
    if (a->off != -1) o = (Q5R5FlagGroup *)((char *)a + a->off);
    for (; o != ts4_offset_array_end32_8815E4F8(a); o++) {
        if (id == o->id) {
            u32 bit = 1;
            bool all = true;
            if (o->items.count < 0x11) {
                Q5R5FlagEnt *e = 0;
                if (o->items.off != -1) e = (Q5R5FlagEnt *)((char *)&o->items + o->items.off);
                for (; e != ts4_offset_array_end20_8815E520(&o->items); e++) {
                    u8 v = (u8)(mask & bit);
                    bit <<= 1;
                    *(u8 *)&e->on = v;
                    all &= e->on;
                }
                o->all_on = all;
            }
        }
    }
}
