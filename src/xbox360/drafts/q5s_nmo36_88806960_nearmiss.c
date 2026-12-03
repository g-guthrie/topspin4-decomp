/* nearmiss: 2 off; blocker: second key-init schedule (target `addi r4,r1,0x50` right after `stw r29,0x50`)
 * nmo36 2026-12-03: fn_88806960 (size 0xd0), copy one script key into another: args 1 and 2 are tables,
 * key 1 via ts4_lua_key3_valid_888063B0, key 2 via ts4_lua_key3_valid_alt_88806428, then
 * ts4_get_u32_off0_88165360(&dst, &src). Sibling of src/xbox360/q5s_nmo36_nm_script_key_set.c.
 * Check: tools/fn_check_ltcg.py src/xbox360/drafts/q5s_nmo36_88806960_nearmiss.c ts4_script_key_copy_88806960=0x88806960 --flags /Oc
 * Layout solved: head 0x50 (both reads), source key 0x58, destination key 0x68, object 0x80 = separate Head + Key s + Key d
 * (declared s before d). Only diff: the addi r4,0x50 / stw r30,0x58 pair in the second init is swapped.
 * Tried, no MATCH: all 120 orders of the five second-init stores; one head reused vs two scoped heads; scoped
 * object per block; early return instead of nested if. Worse: an inline head/key init helper (13 off, layout moves),
 * combined Reader for either read (11-17 off).
 * Also holds the best tries for fn_888055E0 / fn_88805698 (push key-unset / key-zero bools, 19 off each): the
 * target shares r31 between the frame pointer and 0xFFFFF and needs only r29-r31; inline init/unset/type helpers,
 * scoped reader, and r.f-first variants all keep a fourth saved register. */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct lua_State lua_State;
typedef struct Q5sNmo36SkFrame { lua_State *L; } Q5sNmo36SkFrame;
typedef struct Q5sNmo36SkCtx { char pad[0x6C]; Q5sNmo36SkFrame *frame; } Q5sNmo36SkCtx;
typedef struct Q5sNmo36SkArgs { Q5sNmo36SkCtx *ctx; } Q5sNmo36SkArgs;
typedef struct Q5sNmo36SkKey { void *p; u32 limit; int q; } Q5sNmo36SkKey;
typedef struct Q5sNmo36SkReader { Q5sNmo36SkFrame *f; int idx; Q5sNmo36SkKey k; } Q5sNmo36SkReader;
typedef struct Q5sNmo36SkHead { Q5sNmo36SkFrame *f; int idx; } Q5sNmo36SkHead;
typedef struct Q5sNmo36SkStk { void *L; int idx; } Q5sNmo36SkStk;
typedef struct Q5sNmo36SkObj { int w[8]; } Q5sNmo36SkObj;
extern int lib3_lua_type_88822738(lua_State *L, int idx);
extern Q5sNmo36SkObj *ts4_if_call_seq_u32_off8_88837608(Q5sNmo36SkObj *out, void *r);
extern u8 ts4_lua_key3_valid_888063B0(Q5sNmo36SkObj *o, Q5sNmo36SkKey *k);
extern u8 ts4_lua_key3_valid_alt_88806428(Q5sNmo36SkObj *o, Q5sNmo36SkKey *k);
extern Q5sNmo36SkStk *ts4_call_seq_u32_off0_881B1B08(void *out, Q5sNmo36SkArgs *a, double v);
extern Q5sNmo36SkStk *ts4_call_seq_u32_off0_881B1C90(void *out, Q5sNmo36SkArgs *a, u32 v);
extern u8 ts4_lua_key3_read_88805400(Q5sNmo36SkObj *o, Q5sNmo36SkKey *k);
extern u8 ts4_lua_key3_read_alt_888054F0(Q5sNmo36SkObj *o, Q5sNmo36SkKey *k);
extern void ts4_get_u32_off0_88165360(Q5sNmo36SkKey *dst, Q5sNmo36SkKey *src);
static u8 q5s_nmo36_key_unset(Q5sNmo36SkKey *k) { return k->p == 0 || k->limit == 0xFFFFF; }
int ts4_script_key_push_unset_888055E0(void *self, Q5sNmo36SkArgs *a)
{
    Q5sNmo36SkFrame *fr = a->ctx->frame;
    Q5sNmo36SkReader r;
    Q5sNmo36SkObj o;
    (void)self;
    if (lib3_lua_type_88822738(fr->L, 1) != 5) return 0;
    r.f = fr; r.idx = 1; r.k.p = 0; r.k.q = 0; r.k.limit = 0xFFFFF;
    if (!ts4_lua_key3_read_88805400(ts4_if_call_seq_u32_off8_88837608(&o, &r), &r.k)) return 0;
    ts4_call_seq_u32_off0_881B1C90(&r, a, q5s_nmo36_key_unset(&r.k));
    return 1;
}
int ts4_script_key_push_zero_88805698(void *self, Q5sNmo36SkArgs *a)
{
    Q5sNmo36SkFrame *fr = a->ctx->frame;
    Q5sNmo36SkReader r;
    Q5sNmo36SkObj o;
    (void)self;
    if (lib3_lua_type_88822738(fr->L, 1) != 5) return 0;
    r.f = fr; r.idx = 1; r.k.p = 0; r.k.q = 0; r.k.limit = 0xFFFFF;
    ts4_lua_key3_read_alt_888054F0(ts4_if_call_seq_u32_off8_88837608(&o, &r), &r.k);
    ts4_call_seq_u32_off0_881B1C90(&r, a, !q5s_nmo36_key_unset(&r.k) && r.k.limit == 0);
    return 1;
}
int ts4_script_key_copy_88806960(void *self, Q5sNmo36SkArgs *a)
{
    Q5sNmo36SkFrame *fr = a->ctx->frame;
    Q5sNmo36SkKey s;
    Q5sNmo36SkKey d;
    Q5sNmo36SkObj o;
    (void)self;
    if (lib3_lua_type_88822738(fr->L, 1) == 5 && lib3_lua_type_88822738(fr->L, 2) == 5) {
        u8 ok;
        {
            Q5sNmo36SkHead h;
            h.f = fr; d.p = 0; d.q = 0; d.limit = 0xFFFFF; h.idx = 1;
            ok = ts4_lua_key3_valid_888063B0(ts4_if_call_seq_u32_off8_88837608(&o, &h), &d);
        }
        if (ok) {
            Q5sNmo36SkHead h;
            h.f = fr; s.p = 0; h.idx = 2; s.q = 0; s.limit = 0xFFFFF;
            if (ts4_lua_key3_valid_alt_88806428(ts4_if_call_seq_u32_off8_88837608(&o, &h), &s))
                ts4_get_u32_off0_88165360(&d, &s);
        }
    }
    return 0;
}
