/* Player movement: bind a planner helper to its context (Swing_DLL.xex 0x8865E638, 0x6c bytes).
 * Remembers the context, points at the +0xab0 block of its holder's base and at the +0x9d0 sub-block,
 * then looks up key 0xb746006e in the block's +0x20 table.
 * Match (F1 2026-12-10, LTCG /Oc): the context and the block are re-read through inline accessors after
 * their stores (the target's `mr r9,r4` and `clrrwi r10,r5,0` copies), and the key lives in an inline
 * find helper. */
#include "include/ts4/ts4.h"

typedef struct Q5f1Blk { char pad[0x20]; Ts4RelArray table; } Q5f1Blk;
typedef struct Q5f1Holder { char pad[0x6c]; char *base; } Q5f1Holder;
typedef struct Q5f1Ctx { char pad[0x44]; Q5f1Holder *holder; char pad48[0x2c]; char *sub; } Q5f1Ctx;
typedef struct Q5f1Binder { void *vtbl; Q5f1Ctx *ctx; void *found; Q5f1Blk *blk; char *sub; } Q5f1Binder;
void *ts4_relarr14_find_key_8826D010(Ts4RelArray *self, const unsigned int *key);

static __inline Q5f1Blk *q5f1_blk_of(Q5f1Binder *b) { return b->blk; }
static __inline Q5f1Ctx *q5f1_ctx_of(Q5f1Binder *b) { return b->ctx; }
static __inline void *q5f1_find(Q5f1Blk *blk, unsigned int k)
{
    unsigned int key = k;
    return ts4_relarr14_find_key_8826D010(&blk->table, &key);
}

void ts4_move_bind_ctx_8865E638(Q5f1Binder *b, Q5f1Ctx *c)
{
    b->ctx = c;
    b->blk = (Q5f1Blk *)(c->holder->base + 0xab0);
    b->sub = q5f1_ctx_of(b)->sub + 0x9d0;
    b->found = q5f1_find(q5f1_blk_of(b), 0xb746006e);
}
