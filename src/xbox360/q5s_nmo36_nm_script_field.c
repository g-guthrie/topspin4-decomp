/* Script table field helpers (Swing_DLL.xex 0x888058B0, 0x88808C68, 0x88808D18). Lua arg 1 is a table; a
   {frame, 1} stack context reads a named field (ts4_lua_get_string_field_881B36D0) into a 0x20-byte script ref
   (ts4_if_call_seq_u32_off8_88837608), which is released with ts4_lua_ref_reset_881B19A0. The context and the
   getter result live in an inner block so later temporaries reuse their slots. /Oc. */
typedef unsigned int u32;
typedef struct lua_State lua_State;
typedef struct Q5sNmo36FdFrame { lua_State *L; } Q5sNmo36FdFrame;
typedef struct Q5sNmo36FdCtx { char pad[0x6C]; Q5sNmo36FdFrame *frame; } Q5sNmo36FdCtx;
typedef struct Q5sNmo36FdArgs { Q5sNmo36FdCtx *ctx; } Q5sNmo36FdArgs;
typedef struct Q5sNmo36FdHead { Q5sNmo36FdFrame *f; int idx; } Q5sNmo36FdHead;
typedef struct Q5sNmo36FdRes { void *pl; int count; } Q5sNmo36FdRes;
typedef struct Q5sNmo36FdRef { u32 w0, w1; int kind; u32 w3, w4, w5, w6, w7; } Q5sNmo36FdRef;

extern char lbl_880E3038[];
extern char lbl_880E3638[];
extern char lbl_880E3644[];
extern int lib3_lua_type_88822738(lua_State *L, int idx);
extern double ts4_lua_tonumber_88822420(lua_State *L, int idx);
extern Q5sNmo36FdRes *ts4_lua_get_string_field_881B36D0(Q5sNmo36FdRes *out, Q5sNmo36FdHead *c, const char *name);
extern void ts4_lua_set_string_field_881B3640(Q5sNmo36FdHead *c, const char *name, u32 v);
extern Q5sNmo36FdRef *ts4_if_call_seq_u32_off8_88837608(Q5sNmo36FdRef *out, void *r);
extern int ts4_lua_table_count_88838010(Q5sNmo36FdRef *t);
extern void ts4_lua_ref_reset_881B19A0(Q5sNmo36FdRef *r);
extern Q5sNmo36FdRes *ts4_call_seq_u32_off0_881B1B08(void *out, Q5sNmo36FdArgs *a, double v);

/* 0x888058B0: if field lbl_880E3038 of arg 1 holds a light userdata (kind 2), overwrite it with (u32)arg 2.
   The redundant kind != 0 test is in the target. */
int ts4_script_set_field_888058B0(void *self, Q5sNmo36FdArgs *a)
{
    Q5sNmo36FdFrame *fr = a->ctx->frame;
    (void)self;
    if (lib3_lua_type_88822738(fr->L, 1) == 5 && lib3_lua_type_88822738(fr->L, 2) == 3) {
        Q5sNmo36FdRef t;
        {
            Q5sNmo36FdHead h;
            Q5sNmo36FdRes g;
            h.f = fr; h.idx = 1;
            ts4_if_call_seq_u32_off8_88837608(&t, ts4_lua_get_string_field_881B36D0(&g, &h, lbl_880E3038));
        }
        if (t.kind != 0 && t.kind == 2) {
            Q5sNmo36FdHead h;
            u32 v = (u32)ts4_lua_tonumber_88822420(fr->L, 2);
            h.f = fr; h.idx = 1;
            ts4_lua_set_string_field_881B3640(&h, lbl_880E3038, v);
        }
        ts4_lua_ref_reset_881B19A0(&t);
    }
    return 0;
}

/* 0x88808C68 / 0x88808D18: push the element count of table field lbl_880E3644 / lbl_880E3638 of arg 1. */
#define Q5S_NMO36_FIELD_COUNT(NAME, LBL) \
int NAME(void *self, Q5sNmo36FdArgs *a) \
{ \
    Q5sNmo36FdFrame *fr = a->ctx->frame; \
    (void)self; \
    if (lib3_lua_type_88822738(fr->L, 1) != 5) return 0; \
    { \
        Q5sNmo36FdRef t; \
        { \
            Q5sNmo36FdHead h; \
            Q5sNmo36FdRes g; \
            h.f = fr; h.idx = 1; \
            ts4_if_call_seq_u32_off8_88837608(&t, ts4_lua_get_string_field_881B36D0(&g, &h, LBL)); \
        } \
        { \
            Q5sNmo36FdRes s; \
            ts4_call_seq_u32_off0_881B1B08(&s, a, (double)ts4_lua_table_count_88838010(&t)); \
        } \
        ts4_lua_ref_reset_881B19A0(&t); \
    } \
    return 1; \
}
Q5S_NMO36_FIELD_COUNT(ts4_script_field_count_3644_88808C68, lbl_880E3644)
Q5S_NMO36_FIELD_COUNT(ts4_script_field_count_3638_88808D18, lbl_880E3638)
