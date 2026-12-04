/* nearmiss: 9 off; blocker: schedule of the `li 1` / 0xFFFFF materialisation in the key init
 * nmo36 2026-12-03: fn_88808240 (size 0xb4), set a script key from a Lua string: arg 1 resolves to a key via
 * ts4_lua_key3_valid_alt_88806428, then ts4_assign_formatted_text(lib3_lua_tostring_88822888(L, 2)) is passed to
 * ts4_handle_fwd_slot80_8860A870 and freed with ts4_destroy_owned_object. No lua_type check on arg 1.
 * Check: tools/fn_check_ltcg.py src/xbox360/drafts/q5s_nmo36_88808240_nearmiss.c ts4_script_key_set_text_88808240=0x88808240 --flags /Oc
 * Layout and single-exit shape solved (Head 0x50, Key 0x58, Text 0x68, object 0x80; `int n = 0 ... n = 1; return n`
 * gives the target's `mr r30,r11` zero reuse). Remaining: the target puts li r8,1 before ori r7 and the idx store first.
 * Tried, no MATCH: all 120 orders of the five init stores; n declared first / assigned after init; u8 n (19 off);
 * key fields initialised from n. Worse: combined Reader (41 off), early return 0 (two epilogues). */
typedef unsigned int u32; typedef unsigned char u8;
typedef struct lua_State lua_State;
typedef struct Q5sNmo36SkFrame { lua_State *L; } Q5sNmo36SkFrame;
typedef struct Q5sNmo36SkCtx { char pad[0x6C]; Q5sNmo36SkFrame *frame; } Q5sNmo36SkCtx;
typedef struct Q5sNmo36SkArgs { Q5sNmo36SkCtx *ctx; } Q5sNmo36SkArgs;
typedef struct Q5sNmo36SkHead { Q5sNmo36SkFrame *f; int idx; } Q5sNmo36SkHead;
typedef struct Q5sNmo36SkKey { void *p; u32 limit; int q; } Q5sNmo36SkKey;
typedef struct Q5sNmo36SkReader { Q5sNmo36SkFrame *f; int idx; Q5sNmo36SkKey k; } Q5sNmo36SkReader;
typedef struct Q5sNmo36SkStk { void *L; int idx; } Q5sNmo36SkStk;
typedef struct Q5sNmo36SkObj { int w[8]; } Q5sNmo36SkObj;
typedef struct Q5sNmo36SkText { char *b; char *e; char *c; } Q5sNmo36SkText;
extern int lib3_lua_type_88822738(lua_State *L, int idx);
extern const char *lib3_lua_tostring_88822888(lua_State *L, int idx);
extern char lbl_880E3644[];
extern char lbl_880E3638[];
extern Q5sNmo36SkStk *ts4_lua_get_string_field_881B36D0(Q5sNmo36SkStk *out, Q5sNmo36SkHead *c, const char *name);
extern Q5sNmo36SkObj *ts4_if_call_seq_u32_off8_88837608(Q5sNmo36SkObj *out, void *r);
extern int ts4_lua_table_count_88838010(Q5sNmo36SkObj *t);
extern void ts4_lua_ref_reset_881B19A0(Q5sNmo36SkObj *t);
extern Q5sNmo36SkStk *ts4_call_seq_u32_off0_881B1B08(void *out, Q5sNmo36SkArgs *a, double v);
extern u8 ts4_lua_key3_valid_alt_88806428(Q5sNmo36SkObj *o, Q5sNmo36SkKey *k);
extern void *ts4_assign_formatted_text(Q5sNmo36SkText *t, const char *s);
extern void ts4_handle_fwd_slot80_8860A870(Q5sNmo36SkKey *k, Q5sNmo36SkText *t);
extern void ts4_destroy_owned_object(void *p);
#define COUNTER(NAME, LBL) \
int NAME(void *self, Q5sNmo36SkArgs *a) \
{ \
    Q5sNmo36SkFrame *fr = a->ctx->frame; \
    (void)self; \
    if (lib3_lua_type_88822738(fr->L, 1) != 5) return 0; \
    { \
        Q5sNmo36SkObj t; \
        { \
            Q5sNmo36SkHead h; \
            Q5sNmo36SkStk g; \
            h.f = fr; h.idx = 1; \
            ts4_if_call_seq_u32_off8_88837608(&t, ts4_lua_get_string_field_881B36D0(&g, &h, LBL)); \
        } \
        { \
            Q5sNmo36SkStk s; \
            ts4_call_seq_u32_off0_881B1B08(&s, a, (double)ts4_lua_table_count_88838010(&t)); \
        } \
        ts4_lua_ref_reset_881B19A0(&t); \
    } \
    return 1; \
}
COUNTER(ts4_script_table_count_3644_88808C68, lbl_880E3644)
COUNTER(ts4_script_table_count_3638_88808D18, lbl_880E3638)
int ts4_script_key_set_text_88808240(void *self, Q5sNmo36SkArgs *a)
{
    Q5sNmo36SkFrame *fr = a->ctx->frame;
    Q5sNmo36SkHead h;
    Q5sNmo36SkKey k;
    Q5sNmo36SkText s;
    Q5sNmo36SkObj o;
    int n = 0;
    (void)self;
    h.f = fr; h.idx = 1; k.p = 0; k.q = 0; k.limit = 0xFFFFF;
    if (ts4_lua_key3_valid_alt_88806428(ts4_if_call_seq_u32_off8_88837608(&o, &h), &k)) {
        ts4_assign_formatted_text(&s, lib3_lua_tostring_88822888(fr->L, 2));
        ts4_handle_fwd_slot80_8860A870(&k, &s);
        ts4_destroy_owned_object(s.b);
        n = 1;
    }
    return n;
}
