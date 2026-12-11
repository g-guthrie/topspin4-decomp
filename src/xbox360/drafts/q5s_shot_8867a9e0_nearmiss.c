/* nearmiss: 94 off (LTCG, /Oc; contexts flags(/Ob1) me_ts4_cursor_out_of_range_886603C0.c,
 * me_ts4_vec_with_offset_8867A908.c, w6b_ctx_a7c0.c, fk5_001.c, pp1_pool_primer.c; fk5_001.c must be
 * /Ob1 or 0x8865EBF8 is inlined).
 * Blocker (tool limit, evidence): the target keeps p->match in volatile r5 across the call to
 * ts4_cursor_out_of_range_886603C0 (LTCG register knowledge) yet reloads p->cursor after it, and loads
 * link->pred / pred->begin twice (once for frame, once for pos) while link/index are loaded once.
 * With the callee in context our link CSEs p->cursor across the call; with it as an opaque stub the
 * reload appears but match moves to a saved register. Other diffs are only scheduling after that.
 * Head (empty check, shared 0x7fffffff tail in r4), cmpw hand tag, z insert via lvlx/vrlimi and the
 * estimate-only length all match. Tried: frame/base read after the calls (not hoisted), second
 * struct view for the pos access, volatile pred read. */
#include "vx1_vector.h"

typedef struct Q5sShotEta_Sample { __vector4 pos; float pad10[5]; int frame; int pad28[2]; } Q5sShotEta_Sample;
typedef struct Q5sShotEta_Pred { char pad0[0x5a0]; Q5sShotEta_Sample *begin; Q5sShotEta_Sample *end; } Q5sShotEta_Pred;
typedef struct Q5sShotEta_Link { char pad0[0x88]; Q5sShotEta_Pred *pred; } Q5sShotEta_Link;
typedef struct Q5sShotEta_Cursor { int index; Q5sShotEta_Link *link; } Q5sShotEta_Cursor;
typedef struct Q5sShotEta_Ball { char pad0[0x24]; Q5sShotEta_Pred *pred; } Q5sShotEta_Ball;
typedef struct Q5sShotEta_Clock { char pad0[0x310]; int frame; } Q5sShotEta_Clock;
typedef struct Q5sShotEta_Match { char pad0[0x30]; Q5sShotEta_Clock *clock; char pad34[0x5c - 0x34]; Q5sShotEta_Ball *ball; } Q5sShotEta_Match;
typedef struct Q5sShotEta_Hand { char pad0[0xb0]; int tag; } Q5sShotEta_Hand;
typedef struct Q5sShotEta_Team { char pad0[0x24]; Q5sShotEta_Hand *hand; } Q5sShotEta_Team;
typedef struct Q5sShotEta_State { char pad0[0xa34]; unsigned char flag; char pada35[0xf04 - 0xa35]; float reach; } Q5sShotEta_State;
typedef struct Q5sShotEta_Player {
    char pad0[0x48];
    Q5sShotEta_Match *match;   /* +0x48 */
    Q5sShotEta_Team *team;     /* +0x4c */
    char pad50[0x74 - 0x50];
    Q5sShotEta_State *state;   /* +0x74 */
    char pad78[0xc8 - 0x78];
    Q5sShotEta_Cursor *cursor; /* +0xc8 */
} Q5sShotEta_Player;
typedef union Q5sShotEta_V { __vector4 v; float f[4]; } Q5sShotEta_V;

extern float g_ts4_script_constants[];
extern const float lbl_8814B45C;
unsigned char ts4_cursor_out_of_range_886603C0(Q5sShotEta_Cursor *c);
void ts4_vec_with_offset_8867A908(Q5sShotEta_Player *p, __vector4 *out, float t);
void ts4_if_get_u32_off4c_8865EBF8(Q5sShotEta_Player *p, __vector4 *point);

static __inline float q5s_shot_eta_z(__vector4 v)
{
    Q5sShotEta_V u;
    u.v = v;
    return u.f[2];
}

static __inline __vector4 q5s_shot_eta_set_z(__vector4 v, float z)
{
    return __vrlimi(v, __lvlx(&z, 0), 2, 2);
}

static __inline float q5s_shot_eta_len3(__vector4 v)
{
    __vector4 zero = __vspltisw(0);
    __vector4 len_sq = __vmsum3fp(v, v);
    __vector4 r = __vrsqrtefp(len_sq);
    Q5sShotEta_V o;
    o.v = __vsel(__vmulfp(len_sq, r), len_sq, __vcmpeqfp(len_sq, zero));
    return o.f[0];
}

int ts4_shot_frames_to_reach_8867A9E0(Q5sShotEta_Player *p)
{
    Q5sShotEta_Match *m = p->match;
    Q5sShotEta_Pred *pr = m->ball->pred;
    Q5sShotEta_Cursor *c;
    Q5sShotEta_State *st;
    __vector4 pos;
    __vector4 tgt;
    float off;
    int frame, base;
    int none = 0x7fffffff;
    if (pr->begin != pr->end && !ts4_cursor_out_of_range_886603C0(p->cursor)) {
    c = p->cursor;
    base = m->clock->frame;
    frame = c->link->pred->begin[c->index].frame;
    pos = c->link->pred->begin[c->index].pos;
    if (p->team->hand->tag == (int)0xA2EDA1E7)
        off = g_ts4_script_constants[0x4f8 / 4];
    else
        off = g_ts4_script_constants[0x20 / 4];
    st = p->state;
    if (!st->flag)
        off = -off;
    pos = q5s_shot_eta_set_z(pos, off + q5s_shot_eta_z(pos));
    tgt = __vspltisw(0);
    ts4_vec_with_offset_8867A908(p, &tgt, g_ts4_script_constants[0x1d4 / 4]);
    ts4_if_get_u32_off4c_8865EBF8(p, &tgt);
    none = frame - (int)(q5s_shot_eta_len3(__vsubfp(pos, tgt)) / (st->reach * lbl_8814B45C)) - base - 15;
    }
    return none;
}
