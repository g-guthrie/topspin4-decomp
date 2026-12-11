/* nearmiss: 26 off, register numbers and one constant-materialisation order only (structure, loads, stores and the
 * two 8890E988 calls are exact). The target numbers every volatile one higher (r10/r11 where ours has r9/r10, also in
 * the block after the calls) and materialises the 0x968230B3 hash before the constants base. Tried: play() inline helper
 * with both argument orders, C++ member form with RelSlot::play/get, rig/sync locals, dead-local pads, sign-test
 * helper/pointer forms, perm_auto 218 candidates (no gain). Concrete blocker: global register numbering offset with no
 * known source lever (regalloc.md). Check: fn_check_ltcg <this> ts4_ai_state_enter_8867E838=0x8867E838 --flags /Oc
 * --context src/xbox360/pp1_pool_primer.c */
extern float g_ts4_script_constants[];
extern float lbl_8814B910; /* 0.5f */
void ts4_loop_call_seq_u32_off2c_8890E988(void *analysers);
typedef struct RelSlot { int offset; int active; } RelSlot;
typedef struct Anim { char p[0x18]; unsigned int clip_hash; char q[0x10]; float blend; } Anim;
typedef struct Rec { char p[0x44]; RelSlot slot; } Rec;
typedef struct Ai { char p[0x28]; Rec *rec; char p2[0x224 - 0x2c]; char g0[0x44]; char g1[4]; } Ai;
typedef struct Sync { char p[0x410]; int lead; char q[0x18]; int idx; char r[0x114]; int partner; } Sync;
typedef struct RigI { char p[0x28]; Sync *sync; } RigI;
typedef struct Bs { char p[0x28]; int f28; } Bs;
typedef struct Mt { char p[0x5c]; Bs *balls; } Mt;
typedef struct St { char p[0x3f0]; float t; } St;
typedef struct Pl { char p[0x48]; Mt *match; char p4[4]; Ai *ai; char q[0xc]; RigI *rig; char r[0x10]; St *state; } Pl;
typedef struct State { void *vt; Pl *pl; char p[0xa0]; unsigned char late; } State;
static __inline Anim *rel(RelSlot *s) { return (Anim *)((char *)s + s->offset); }
static __inline void play(RelSlot *slot, unsigned int hash, float blend)
{
    slot->active = 1;
    rel(slot)->clip_hash = hash;
    rel(slot)->blend = blend;
}
void ts4_ai_state_enter_8867E838(State *s)
{
    RelSlot *slot = &s->pl->ai->rec->slot;
    int lead;
    Ai *ai;
    float d;
    play(slot, 0x968230B3, g_ts4_script_constants[0x50 / 4]);
    {
        Pl *p = s->pl;
        RigI *rig = p->rig;
        lead = p->match->balls->f28;
        rig->sync->partner = lead;
        {
            Sync *sy = rig->sync;
            sy->idx = -1;
            sy->lead = lead;
        }
    }
    ai = s->pl->ai;
    ts4_loop_call_seq_u32_off2c_8890E988(ai->g0);
    ts4_loop_call_seq_u32_off2c_8890E988(ai->g1);
    d = lbl_8814B910 - s->pl->state->t;
    s->late = (unsigned char)(*(unsigned short *)&d >> 15);
}
