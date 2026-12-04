/* nearmiss: 53 off; loop induction pointer: target keeps r30 = entry+0x48 (last pair slot) and addresses a/b/pairs with negative offsets; every C/C++ shape tried (inline helpers, macros, member functions, unrolled loop) picks entry+0x18/+0x30, perm_auto --targeted 473 candidates best 52. Body per-ref shape (reload of the pair rel before hi) already matches. */
/*
 * Top Spin 4 (Swing_DLL.xex): move tuning ramp set-up (q5s round 7, subsystem move).
 */
#include "include/ts4/ts4.h"

void ts4_ramp_slopes_init_88179740(Ts4RelArray *a);

/* {self-relative offset, kind hash} reference; kind 0xF9F12A60 = ramp list (20-byte records). */
typedef struct Ts4MoveRampRef {
    int rel;                                     /* +0x00 */
    unsigned int type;                           /* +0x04 */
} Ts4MoveRampRef;

typedef struct Ts4MoveRampPair {
    Ts4MoveRampRef lo;                           /* +0x00 */
    Ts4MoveRampRef hi;                           /* +0x08 */
} Ts4MoveRampPair;

/* Self-relative pointer to a ramp pair (12-byte slot). */
typedef struct Ts4MoveRampPairRef {
    int rel;                                     /* +0x00 */
    char pad_04[0x8];
} Ts4MoveRampPairRef;

/* One 0x8C-byte entry of the move ramp table. */
typedef struct Ts4MoveRampEntry {
    char pad_00[0x18];
    Ts4MoveRampRef a;                            /* +0x18 */
    char pad_20[0x4];
    Ts4MoveRampRef b;                            /* +0x24 */
    char pad_2c[0x4];
    Ts4MoveRampPairRef pairs[3];                 /* +0x30 +0x3C +0x48 */
    char pad_54[0x38];
} Ts4MoveRampEntry;

typedef struct Ts4MoveRampTable {
    char pad_00[0x8];
    Ts4RelArray entries;                         /* +0x08 */
} Ts4MoveRampTable;

typedef struct Ts4MoveRampOwner {
    char pad_00[0x6C];
    Ts4MoveRampTable *table;                     /* +0x6C */
} Ts4MoveRampOwner;

#define TS4_RAMP_KIND 0xF9F12A60u

static __inline Ts4RelArray *ts4_move_ramp_ref_data(Ts4MoveRampRef *r)
{
    return (Ts4RelArray *)(r->rel + (char *)r);
}

#define TS4_MOVE_RAMP_REF_INIT(r) \
    if ((r).type == TS4_RAMP_KIND) \
        ts4_ramp_slopes_init_88179740(ts4_move_ramp_ref_data(&(r)))

static __inline Ts4MoveRampPair *ts4_move_ramp_pair(Ts4MoveRampPairRef *p)
{
    return (Ts4MoveRampPair *)(p->rel + (char *)p);
}

static __inline void ts4_move_ramp_pair_init(Ts4MoveRampPairRef *p)
{
    TS4_MOVE_RAMP_REF_INIT(ts4_move_ramp_pair(p)->lo);
    TS4_MOVE_RAMP_REF_INIT(ts4_move_ramp_pair(p)->hi);
}

/* 0x8867BB78: precompute the slopes of every ramp list referenced by the move ramp table. */
void ts4_move_ramps_init_8867BB78(Ts4MoveRampOwner *self)
{
    Ts4RelArray *hdr = &self->table->entries;
    Ts4MoveRampEntry *end = 0;
    Ts4MoveRampEntry *it;
    if (hdr->offset != -1)
        end = (Ts4MoveRampEntry *)((char *)hdr + hdr->offset) + hdr->count;
    it = 0;
    if (hdr->offset != -1)
        it = (Ts4MoveRampEntry *)((char *)hdr + hdr->offset);
    for (; it != end; it++) {
        TS4_MOVE_RAMP_REF_INIT(it->a);
        TS4_MOVE_RAMP_REF_INIT(it->b);
        ts4_move_ramp_pair_init(&it->pairs[0]);
        ts4_move_ramp_pair_init(&it->pairs[1]);
        ts4_move_ramp_pair_init(&it->pairs[2]);
    }
}
