/* q5f1u_ctrl: 0x88696D40. For the entry at `index` of the owner's pointer vector (+0x34 -> +4), take its slot
 * number (+0x14, 0..3) and, for each of ten per-slot latch tables, push the table's event id for that slot when
 * the latch is clear and then set the latch to -1 (table 0x77 also appends to the reward list). Last, when the
 * +0x53 latch is set and the +0xa9 word is -1, push 0xEF823202 if the slot's record value (+0x10 in a 0x140-byte
 * self-relative record) is below the tuning value at +0x15c. */
typedef struct Q5f1uEntry { unsigned char pad00[0x14]; int slot; } Q5f1uEntry;
typedef struct Q5f1uVec { Q5f1uEntry **first; Q5f1uEntry **last; } Q5f1uVec;
typedef struct Q5f1uCtx { unsigned char pad00[4]; Q5f1uVec items; } Q5f1uCtx;
typedef struct Q5f1uTune { unsigned char pad00[0x15c]; float limit; } Q5f1uTune;
typedef struct Q5f1uRecs { int off; } Q5f1uRecs;
typedef struct Q5f1uRec { unsigned char pad00[0x10]; float value; unsigned char pad14[0x140 - 0x14]; } Q5f1uRec;
typedef struct Q5f1uData { unsigned char pad00[0x104]; Q5f1uRecs recs; } Q5f1uData;
typedef struct Q5f1uPlayer {
    unsigned char pad00[0x20];
    Q5f1uData *data;            /* +0x20 */
    unsigned char pad24[4];
    Q5f1uTune *tune;            /* +0x28 */
    unsigned char pad2c[8];
    Q5f1uCtx *ctx;              /* +0x34 */
    void *own;                  /* +0x38 */
} Q5f1uPlayer;

extern void ts4_push_pair_886965E0(void *st, unsigned id, int arg);
extern void ts4_shot_reward_list_push_88673630(void *st, unsigned id);

static __inline int q5f1u_empty(Q5f1uVec *v) { return v->first == v->last; }
static __inline Q5f1uEntry **q5f1u_at(Q5f1uVec *v, int i) { return &v->first[i]; }

#define Q5F1U_LATCH(p, k, t) (((int **)(p))[(k) + (t)])

void ts4_slot_events_flush_88696D40(Q5f1uPlayer *p, int index)
{
    Q5f1uRecs *r;
    int k;
    if (q5f1u_empty(&p->ctx->items))
        return;
    if (*q5f1u_at(&p->ctx->items, index) == 0)
        return;
    k = (*q5f1u_at(&p->ctx->items, index))->slot;
    if (k < 0 || k > 3)
        return;
    if (*Q5F1U_LATCH(p, k, 0x63) == 0) {
        ts4_push_pair_886965E0(p->own, 0xaf62f9b9u, k);
        *Q5F1U_LATCH(p, k, 0x63) = -1;
    }
    if (*Q5F1U_LATCH(p, k, 0x5f) == 0) {
        ts4_push_pair_886965E0(p->own, 0xca370ec4u, k);
        *Q5F1U_LATCH(p, k, 0x5f) = -1;
    }
    if (*Q5F1U_LATCH(p, k, 0x67) == 0) {
        ts4_push_pair_886965E0(p->own, 0x6cb36fd3u, k);
        *Q5F1U_LATCH(p, k, 0x67) = -1;
    }
    if (*Q5F1U_LATCH(p, k, 0x6b) == 0) {
        ts4_push_pair_886965E0(p->own, 0x221e130fu, k);
        *Q5F1U_LATCH(p, k, 0x6b) = -1;
    }
    if (*Q5F1U_LATCH(p, k, 0x6f) == 0) {
        ts4_push_pair_886965E0(p->own, 0xaea55abeu, k);
        *Q5F1U_LATCH(p, k, 0x6f) = -1;
    }
    if (*Q5F1U_LATCH(p, k, 0x73) == 0) {
        ts4_push_pair_886965E0(p->own, 0x05d0b6d2u, k);
        *Q5F1U_LATCH(p, k, 0x73) = -1;
    }
    if (*Q5F1U_LATCH(p, k, 0x77) == 0) {
        ts4_push_pair_886965E0(p->own, 0x3689ab7eu, k);
        ts4_shot_reward_list_push_88673630(p->own, 0x3689ab7eu);
        *Q5F1U_LATCH(p, k, 0x77) = -1;
    }
    if (*Q5F1U_LATCH(p, k, 0x83) == 0) {
        ts4_push_pair_886965E0(p->own, 0x319dc754u, k);
        *Q5F1U_LATCH(p, k, 0x83) = -1;
    }
    if (*Q5F1U_LATCH(p, k, 0x87) == 0) {
        ts4_push_pair_886965E0(p->own, 0xd5973f7eu, k);
        *Q5F1U_LATCH(p, k, 0x87) = -1;
    }
    if (*Q5F1U_LATCH(p, k, 0x93) == 0) {
        ts4_push_pair_886965E0(p->own, 0xaa7aebc4u, k);
        *Q5F1U_LATCH(p, k, 0x93) = -1;
    }
    if (*Q5F1U_LATCH(p, k, 0x53) == -1)
        return;
    if (((int *)p)[k + 0xa9] != -1)
        return;
    r = &p->data->recs;
    if (((Q5f1uRec *)((char *)r + r->off))[k].value < p->tune->limit)
        ts4_push_pair_886965E0(p->own, 0xef823202u, k);
}
