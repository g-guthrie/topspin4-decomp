/* nearmiss: 104 off by count (size 0x1d8 vs 0x1f4), structure right; blockers: (1) the target keeps `self` in r4
 * and the found side in r31 (candidate: self r31, side r4); (2) the target stores &state->mark_d8 to 0x50(r1)
 * (dead store, frame 0x80) and reloads self->balls / self->flow at every use (candidate CSEs them into r7);
 * (3) final gate is `and r30,mask,r30` with a subfc/subfe -1/0 mask of `frame < limit` (candidate branches).
 * LTCG /Oc, context src/xbox360/ga1_gameplay_a.c + pool primer. Tried: int** / struct-ref mark handle, cached end,
 * `r &= a<b`, `a<b ? r : 0`. Not tried: C++ member forms, a 0x50 handle built by an inline ctor. */
/* Swing_DLL.xex 0x8867B608 (move): "may the instance simulate this frame". Starts from the flow's
 * +0x324 byte; while the interface is live (+0x1c set, +0x1d clear) it is replaced by
 * `limit (+0x2d4) >= frame` when the flow is not in replay (+0x2dd clear); in replay, and when both
 * ball-system frame marks (+0xd8, +0xb8) are unset or already behind the current frame, the first
 * side without a flagged entity must still be on the flow key it was bound to, else the result is
 * also gated by `frame < limit`. The result is cached in the interface (+0x354). LTCG route, /Oc. */
#ifdef _MSC_VER
#define Q5F1O_INL static __forceinline
#else
#define Q5F1O_INL static inline
#endif
typedef unsigned char u8;
typedef unsigned int u32;
typedef struct Flow {
    char pad_000[0x7c];
    int key;
    char pad_080[0x254];
    int limit;
    char pad_2d8[5];
    u8 replay;
    char pad_2de[0x32];
    int frame;
    char pad_314[0x10];
    u8 enabled;
} Flow;
typedef struct Hud { char pad_00[0x1c]; u8 live; u8 paused; char pad_1e[0x336]; u8 may_simulate; } Hud;
typedef struct BallState { char pad_00[0xb8]; int mark_b8; char pad_bc[0x1c]; int mark_d8; } BallState;
typedef struct Balls { char pad_00[0x20]; BallState *state; } Balls;
typedef struct SideOwner { char pad_00[0x30]; Flow *flow; } SideOwner;
typedef struct Side { char pad_00[0x20]; SideOwner *owner; char pad_24[4]; int key; } Side;
typedef struct Match {
    char pad_00[0x10];
    Side **sides_begin;
    Side **sides_end;
    char pad_18[0x18];
    Flow *flow;
    char pad_34[0x10];
    Hud *hud;
    char pad_48[0x14];
    Balls *balls;
} Match;
extern u32 ts4_any_entity_flag_set_8865A228(Side *list);

Q5F1O_INL u8 q5f1o_live(Hud *h) { return h->live && !h->paused; }
typedef struct MarkRef { int *p; } MarkRef;
Q5F1O_INL u8 q5f1o_unset(MarkRef *mark) { return *mark->p == 0x7fffffff || *mark->p < 0; }
Q5F1O_INL u8 q5f1o_reached(Match *m, int frame) { return frame >= m->flow->frame; }
Q5F1O_INL u8 q5f1o_pending(Match *m, MarkRef *mark)
{
    if (q5f1o_unset(mark))
        return 0;
    return q5f1o_reached(m, *mark->p);
}
u8 ts4_move_may_simulate_8867B608(Match *self);
u8 ts4_move_may_simulate_8867B608(Match *self)
{
    Hud *hud = self->hud;
    u8 r = self->flow->enabled;
    if (q5f1o_live(hud)) {
        if (!self->flow->replay) {
            r = self->flow->limit >= self->flow->frame;
        } else {
            MarkRef mark;
            if (!self->balls)
                return 0;
            mark.p = &self->balls->state->mark_d8;
            if (!q5f1o_pending(self, &mark) && (mark.p = &self->balls->state->mark_b8, !q5f1o_pending(self, &mark))) {
                Side *e = 0;
                Side **end = self->sides_end;
                Side **it;
                for (it = self->sides_begin; it != end; it++) {
                    Side *s = *it;
                    if (s && !(u8)ts4_any_entity_flag_set_8865A228(s)) {
                        e = s;
                        break;
                    }
                }
                if (e->owner->flow->key != e->key)
                    r = self->flow->frame < self->flow->limit ? r : 0;
            }
        }
    }
    hud->may_simulate = r;
    return r;
}
