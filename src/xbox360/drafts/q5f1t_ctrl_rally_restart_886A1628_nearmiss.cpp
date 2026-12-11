/* nearmiss: 23 off / +1 instruction as written (perm best 23); with the slot-table reset declared as returning
 * its argument and that value passed to 8865AF70 the size is right and 9 are off (perm best 9, 109 candidates;
 * 88 statement orders 9-12; inline timer/phase helpers and block locals 9).
 * Blockers: (1) the game does not reload r3 before the call to 8865AF70: it relies on 886643F8 leaving r3 (and
 * r6 = 0) intact. The compiler here uses the callee's r6 preservation but still emits mr r3,r30, unless the
 * callee is declared to return self (a prototype the matched q5s_ctrl_slot_reset.c does not have; same bytes
 * if it did). (2) temp numbering between the two calls: game shots r9, 0x78 r5, limit r4, phase r11/r10; here
 * shots r5, phase r4/r9, 0x78 r11, limit r10, and limit is stored before interval.
 * Check: fn_check_ltcg --flags /Oc, contexts q5s_ctrl_slot_reset.c, w9b_b.c, q5f1l_math_rec188_ctor.cpp,
 * pp1_pool_primer.c (fk3_000.c does not link). Equivalent-tier twin: eq_q5a_gameplay_small_j.c. */
/*
 * Top Spin 4 (Xbox 360, Swing_DLL.xex): rally controller restart (ctrl subsystem, Q5 run F1t).
 * Route: LTCG (/Oc). Spec: work/specs/Q5K/q5f1t_ctrl_rally_restart.json.
 * Byte-exact version of the equivalent-tier ts4_rally_restart_886A1628 in eq_q5a_gameplay_small_j.c.
 */
typedef unsigned int u32;
typedef unsigned char u8;

struct Q5f1lR188_R { Q5f1lR188_R(); };

struct Q5RallyA { char pad[0xf0]; u8 active; };
struct Q5RallyB { char pad[0x19]; u8 active; };
struct Q5RallyFlags { char pad[0xe]; u8 dirty; };
struct Q5RallyC { char pad[0x40]; Q5RallyFlags *flags; };
struct Q5RallyShots { char pad[0x28]; u32 count; char pad2[2]; u8 reset; };
struct Q5RallyAnim { char pad[0x74]; char *anim; };
struct Q5Rally {
    char pad[0x1c];
    Q5RallyC *c;                /* +0x1c */
    Q5RallyAnim *player;        /* +0x20 */
    char pad24[4];
    Q5RallyShots *shots;        /* +0x28 */
    char pad2c[8];
    Q5RallyB *b;                /* +0x34 */
    Q5RallyA *a;                /* +0x38 */
    u8 started;                 /* +0x3c */
    char pad3d[7];
    u32 elapsed;                /* +0x44 */
    u32 interval;               /* +0x48 */
    u32 limit;                  /* +0x4c */
    char pad50[0x28];
    u32 phase;                  /* +0x78 */
    char pad7c[4];
    u8 pending;                 /* +0x80 */
};

extern "C" void ts4_if_call_seq_u32_off34_88696340(Q5Rally *self);
extern "C" void ts4_ctrl_reset_slot_table_886643F8(Q5Rally *self);
extern "C" void ts4_clear_entries_8865AF70(Q5Rally *self);

inline void *operator new(u32, void *p) { return p; }
inline void operator delete(void *, void *) {}

/* Swing_DLL.xex 0x886A1628: restart the rally state: reset the sub-objects, the 0x78 interval, the 0x7fffffff
 * limit and phase 0x968230B3, clear the shot entries (8865AF70), rebuild the player animation record
 * (+0x66c, ctor 88271ED8), then flag the shots for reset. */
extern "C" void ts4_rally_restart_886A1628(Q5Rally *self)
{
    ts4_if_call_seq_u32_off34_88696340(self);
    self->a->active = 0;
    self->b->active = 0;
    self->c->flags->dirty = 1;
    self->started = 1;
    ts4_ctrl_reset_slot_table_886643F8(self);
    self->elapsed = 0;
    self->interval = 0x78;
    self->limit = 0x7fffffff;
    self->shots->count = 0;
    self->pending = 1;
    self->phase = 0x968230B3;
    ts4_clear_entries_8865AF70(self);
    ((Q5f1lR188_R *)(self->player->anim + 0x66c))->Q5f1lR188_R::Q5f1lR188_R();
    self->shots->reset = 1;
}
