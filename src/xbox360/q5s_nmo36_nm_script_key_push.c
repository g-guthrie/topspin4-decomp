/* Script key getters (Swing_DLL.xex 0x88806898-0x88807E28): each checks that Lua arg 1 is a table,
   resolves it to a 12-byte data key {p, limit, q} (limit preset 0xFFFFF) via ts4_if_call_seq_u32_off8_88837608
   plus a key3 validator, reads the keyed value and pushes it back to Lua. Stack layout levers (nmo36):
   a combined 0x14 Reader {f, idx, key} sits 16-aligned at 0x50 with the key at 0x58; a separate 8-byte head plus
   key puts the key at 0x60; a union with the head/reader gives the value or 64-bit conversion temp the same slot.
   88807D48 needs the address-taken u16 copy (lever A) for its lhz register numbering. /Oc. */
typedef unsigned int u32;
typedef unsigned char u8;
typedef long long s64;
typedef struct lua_State lua_State;
typedef struct Q5sNmo36SkFrame { lua_State *L; } Q5sNmo36SkFrame;
typedef struct Q5sNmo36SkCtx { char pad[0x6C]; Q5sNmo36SkFrame *frame; } Q5sNmo36SkCtx;
typedef struct Q5sNmo36SkArgs { Q5sNmo36SkCtx *ctx; } Q5sNmo36SkArgs;
typedef struct Q5sNmo36SkKey { void *p; u32 limit; int q; } Q5sNmo36SkKey;
typedef struct Q5sNmo36SkReader { Q5sNmo36SkFrame *f; int idx; Q5sNmo36SkKey k; } Q5sNmo36SkReader;
typedef struct Q5sNmo36SkHead { Q5sNmo36SkFrame *f; int idx; } Q5sNmo36SkHead;
typedef struct Q5sNmo36SkStk { void *L; int idx; } Q5sNmo36SkStk;
typedef struct Q5sNmo36SkObj { int w[8]; } Q5sNmo36SkObj;
typedef struct Q5sNmo36SkHash { u32 v; } Q5sNmo36SkHash;
typedef struct Q5sNmo36SkSink { void **vt; } Q5sNmo36SkSink;
typedef unsigned short *(*Q5sNmo36SkReadU16)(Q5sNmo36SkSink *self, Q5sNmo36SkKey *k, u32 limit, int mode);
typedef Q5sNmo36SkHash (*Q5sNmo36SkGetHash)(Q5sNmo36SkSink *self, Q5sNmo36SkKey *k, u32 limit);

extern int lib3_lua_type_88822738(lua_State *L, int idx);
extern Q5sNmo36SkObj *ts4_if_call_seq_u32_off8_88837608(Q5sNmo36SkObj *out, void *r);
extern u8 ts4_lua_key3_valid_888063B0(Q5sNmo36SkObj *o, Q5sNmo36SkKey *k);
extern u8 ts4_lua_key3_valid_alt_88806428(Q5sNmo36SkObj *o, Q5sNmo36SkKey *k);
extern double ts4_if_get_u32_off0_8816CCE0(Q5sNmo36SkKey *k);
extern u32 ts4_gp0_xdata_get_bool_88163C60(Q5sNmo36SkKey *k);
extern void ts4_xdata_get_u32_88169350(Q5sNmo36SkHash *out, Q5sNmo36SkKey *k);
extern u32 ts4_handle_fwd_slot1c_8860ABB0(Q5sNmo36SkKey *k);
extern Q5sNmo36SkStk *ts4_call_seq_u32_off0_881B1A98(void *out, Q5sNmo36SkArgs *a, Q5sNmo36SkHash v);
extern Q5sNmo36SkStk *ts4_call_seq_u32_off0_881B1B08(void *out, Q5sNmo36SkArgs *a, double v);
extern Q5sNmo36SkStk *ts4_call_seq_u32_off0_881B1C90(void *out, Q5sNmo36SkArgs *a, u32 v);
extern double g_ts4_script_constants[];

/* 0x88807C98: push the key's float (as double). */
int ts4_script_key_push_float_88807C98(void *self, Q5sNmo36SkArgs *a)
{
    Q5sNmo36SkFrame *fr = a->ctx->frame;
    Q5sNmo36SkReader r;
    Q5sNmo36SkObj o;
    Q5sNmo36SkObj *t;
    (void)self;
    if (lib3_lua_type_88822738(fr->L, 1) != 5) return 0;
    r.f = fr; r.k.p = 0; r.k.q = 0; r.k.limit = 0xFFFFF; r.idx = 1;
    t = ts4_if_call_seq_u32_off8_88837608(&o, &r);
    if (!ts4_lua_key3_valid_888063B0(t, &r.k)) return 0;
    ts4_call_seq_u32_off0_881B1B08(&r, a, ts4_if_get_u32_off0_8816CCE0(&r.k));
    return 1;
}

/* 0x88807970: push the key's bool. */
int ts4_script_key_push_bool_88807970(void *self, Q5sNmo36SkArgs *a)
{
    Q5sNmo36SkFrame *fr = a->ctx->frame;
    Q5sNmo36SkReader r;
    Q5sNmo36SkObj o;
    Q5sNmo36SkObj *t;
    (void)self;
    if (lib3_lua_type_88822738(fr->L, 1) != 5) return 0;
    r.f = fr; r.k.p = 0; r.k.q = 0; r.k.limit = 0xFFFFF; r.idx = 1;
    t = ts4_if_call_seq_u32_off8_88837608(&o, &r);
    if (!ts4_lua_key3_valid_888063B0(t, &r.k)) return 0;
    ts4_call_seq_u32_off0_881B1C90(&r, a, ts4_gp0_xdata_get_bool_88163C60(&r.k));
    return 1;
}

/* 0x88807BE0: push the key's 32-bit hash; the hash shares the head slot (0x50) via a union. */
int ts4_script_key_push_hash_88807BE0(void *self, Q5sNmo36SkArgs *a)
{
    Q5sNmo36SkFrame *fr = a->ctx->frame;
    union { Q5sNmo36SkHead h; Q5sNmo36SkHash v; } u;
    Q5sNmo36SkStk s;
    Q5sNmo36SkKey r;
    Q5sNmo36SkObj o;
    (void)self;
    if (lib3_lua_type_88822738(fr->L, 1) != 5) return 0;
    u.h.f = fr; r.p = 0; r.q = 0; r.limit = 0xFFFFF; u.h.idx = 1;
    if (!ts4_lua_key3_valid_888063B0(ts4_if_call_seq_u32_off8_88837608(&o, &u.h), &r)) return 0;
    ts4_xdata_get_u32_88169350(&u.v, &r);
    ts4_call_seq_u32_off0_881B1A98(&s, a, u.v);
    return 1;
}

/* 0x88807D48: push the key's u16 (vtable slot 10, mode 2) as a number; the reader, push out-slot and
   int->double temp share 0x50. Takes the args in r3 (reached through the fk2_006.c tail stub 0x88808F58,
   which calls it by its fn_ name, so the placeholder name is kept). */
int fn_88807D48(Q5sNmo36SkArgs *a)
{
    Q5sNmo36SkFrame *fr = a->ctx->frame;
    if (lib3_lua_type_88822738(fr->L, 1) == 5) {
        union { Q5sNmo36SkReader h; Q5sNmo36SkStk s; s64 v; } u;
        {
            Q5sNmo36SkObj o;
            u.h.f = fr; u.h.k.p = 0; u.h.k.q = 0; u.h.k.limit = 0xFFFFF; u.h.idx = 1;
            if (!ts4_lua_key3_valid_888063B0(ts4_if_call_seq_u32_off8_88837608(&o, &u.h), &u.h.k))
                goto fail;
            {
                unsigned short t;
                unsigned short *pt = &t;
                *pt = *((Q5sNmo36SkReadU16)((Q5sNmo36SkSink *)u.h.k.p)->vt[10])((Q5sNmo36SkSink *)u.h.k.p, &u.h.k, u.h.k.limit, 2);
                u.v = t;
            }
        }
        ts4_call_seq_u32_off0_881B1B08(&u.s, a, (double)u.v);
        return 1;
    }
fail:
    return 0;
}

/* 0x88806898: push the hash returned by the key sink's vtable slot 3. */
int ts4_script_key_push_hash3_88806898(void *self, Q5sNmo36SkArgs *a)
{
    Q5sNmo36SkFrame *fr = a->ctx->frame;
    Q5sNmo36SkReader r;
    Q5sNmo36SkObj o;
    Q5sNmo36SkObj *t;
    (void)self;
    if (lib3_lua_type_88822738(fr->L, 1) != 5) return 0;
    r.f = fr; r.k.p = 0; r.k.q = 0; r.k.limit = 0xFFFFF; r.idx = 1;
    t = ts4_if_call_seq_u32_off8_88837608(&o, &r);
    if (!ts4_lua_key3_valid_888063B0(t, &r.k)) return 0;
    ts4_call_seq_u32_off0_881B1A98(&r, a, ((Q5sNmo36SkGetHash)((Q5sNmo36SkSink *)r.k.p)->vt[3])((Q5sNmo36SkSink *)r.k.p, &r.k, r.k.limit));
    return 1;
}

/* 0x88807E28: push handle slot 0x1C as a number, or 0.0 (g_ts4_script_constants[11], loaded through the
   array base) when the key does not validate. */
int ts4_script_handle_push_1c_88807E28(void *self, Q5sNmo36SkArgs *a)
{
    Q5sNmo36SkFrame *fr = a->ctx->frame;
    Q5sNmo36SkKey r;
    u8 ok;
    (void)self;
    if (lib3_lua_type_88822738(fr->L, 1) != 5) return 0;
    {
        Q5sNmo36SkHead h;
        Q5sNmo36SkObj o;
        h.f = fr; r.p = 0; r.q = 0; r.limit = 0xFFFFF; h.idx = 1;
        ok = ts4_lua_key3_valid_alt_88806428(ts4_if_call_seq_u32_off8_88837608(&o, &h), &r);
    }
    if (!ok) {
        Q5sNmo36SkStk s;
        ts4_call_seq_u32_off0_881B1B08(&s, a, g_ts4_script_constants[11]);
    } else {
        Q5sNmo36SkStk s;
        ts4_call_seq_u32_off0_881B1B08(&s, a, (double)ts4_handle_fwd_slot1c_8860ABB0(&r));
    }
    return 1;
}
