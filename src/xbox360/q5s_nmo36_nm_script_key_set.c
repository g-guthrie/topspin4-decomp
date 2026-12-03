/* Script key setters (Swing_DLL.xex 0x88807138-0x888080E8): Lua arg 1 must be a table and arg 2 a number
   (bool for 0x88807138); arg 1 resolves to a 12-byte data key {p, limit, q} (limit preset 0xFFFFF) through
   ts4_if_call_seq_u32_off8_88837608 plus a key3 validator, then the converted arg 2 is written through the key.
   Levers (nmo36): the 8-byte head and the scratch object live in an inner block so the converted value (or the
   fctidz/fctiwz temp) reuses the head slot at 0x50 while the key stays at 0x58; the validator result goes in a
   u8 local. In 0x88807200 a static helper testing for an unset key (p == 0 or limit == 0xFFFFF) is what lets the
   zero and 0xFFFFF registers be shared with the key init. /Oc. */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct lua_State lua_State;
typedef struct Q5sNmo36SkFrame { lua_State *L; } Q5sNmo36SkFrame;
typedef struct Q5sNmo36SkCtx { char pad[0x6C]; Q5sNmo36SkFrame *frame; } Q5sNmo36SkCtx;
typedef struct Q5sNmo36SkArgs { Q5sNmo36SkCtx *ctx; } Q5sNmo36SkArgs;
typedef struct Q5sNmo36SkKey { void *p; u32 limit; int q; } Q5sNmo36SkKey;
typedef struct Q5sNmo36SkHead { Q5sNmo36SkFrame *f; int idx; } Q5sNmo36SkHead;
typedef struct Q5sNmo36SkObj { int w[8]; } Q5sNmo36SkObj;
typedef struct Q5sNmo36SkSink { void **vt; } Q5sNmo36SkSink;
typedef void *(*Q5sNmo36SkRead)(Q5sNmo36SkSink *self, Q5sNmo36SkKey *k, u32 limit, int mode);

extern int lib3_lua_type_88822738(lua_State *L, int idx);
extern int ts4_lua_toboolean_88822398(lua_State *L, int idx);
extern double ts4_lua_tonumber_88822420(lua_State *L, int idx);
extern Q5sNmo36SkObj *ts4_if_call_seq_u32_off8_88837608(Q5sNmo36SkObj *out, void *r);
extern u8 ts4_lua_key3_valid_888063B0(Q5sNmo36SkObj *o, Q5sNmo36SkKey *k);
extern u8 ts4_lua_key3_valid_alt_88806428(Q5sNmo36SkObj *o, Q5sNmo36SkKey *k);
extern void ts4_clone_byte_with_object_context(Q5sNmo36SkKey *k, u8 *v);
extern void ts4_get_u32_off0_88177A68(Q5sNmo36SkKey *k, short *v);
extern void ts4_get_u32_off0_8822AFE8(Q5sNmo36SkKey *k, void *v);
extern void ts4_handle_fwd_slot6c_8860A988(Q5sNmo36SkKey *k, u32 *v);
extern void ts4_handle_fwd_slot64_8860AAB0(Q5sNmo36SkKey *k, u32 *v);

static u8 q5s_nmo36_key_unset(Q5sNmo36SkKey *k)
{
    return k->p == 0 || k->limit == 0xFFFFF;
}

/* 0x88807138: arg 2 boolean -> byte. */
int ts4_script_key_set_bool_88807138(void *self, Q5sNmo36SkArgs *a)
{
    Q5sNmo36SkFrame *fr = a->ctx->frame;
    Q5sNmo36SkHead h;
    Q5sNmo36SkKey r;
    Q5sNmo36SkObj o;
    (void)self;
    if (lib3_lua_type_88822738(fr->L, 1) == 5 && lib3_lua_type_88822738(fr->L, 2) == 1) {
        h.f = fr; r.p = 0; r.q = 0; r.limit = 0xFFFFF; h.idx = 1;
        if (ts4_lua_key3_valid_888063B0(ts4_if_call_seq_u32_off8_88837608(&o, &h), &r)) {
            u8 b = ts4_lua_toboolean_88822398(fr->L, 2) != 0;
            ts4_clone_byte_with_object_context(&r, &b);
        }
    }
    return 0;
}

#define Q5S_NMO36_SETTER(NAME, VALID, T, SET) \
int NAME(void *self, Q5sNmo36SkArgs *a) \
{ \
    Q5sNmo36SkFrame *fr = a->ctx->frame; \
    (void)self; \
    if (lib3_lua_type_88822738(fr->L, 1) == 5 && lib3_lua_type_88822738(fr->L, 2) == 3) { \
        Q5sNmo36SkKey r; \
        u8 ok; \
        { \
            Q5sNmo36SkHead h; \
            Q5sNmo36SkObj o; \
            h.f = fr; r.p = 0; r.q = 0; r.limit = 0xFFFFF; h.idx = 1; \
            ok = VALID(ts4_if_call_seq_u32_off8_88837608(&o, &h), &r); \
        } \
        if (ok) { \
            T v = (T)ts4_lua_tonumber_88822420(fr->L, 2); \
            SET(&r, &v); \
        } \
    } \
    return 0; \
}

/* 0x88807570 u8, 0x88807700 s16, 0x88807638 u32, 0x888078A8 s32. */
Q5S_NMO36_SETTER(ts4_script_key_set_u8_88807570, ts4_lua_key3_valid_888063B0, u8, ts4_clone_byte_with_object_context)
Q5S_NMO36_SETTER(ts4_script_key_set_s16_88807700, ts4_lua_key3_valid_888063B0, short, ts4_get_u32_off0_88177A68)
Q5S_NMO36_SETTER(ts4_script_key_set_u32_88807638, ts4_lua_key3_valid_888063B0, u32, ts4_get_u32_off0_8822AFE8)
Q5S_NMO36_SETTER(ts4_script_key_set_s32_888078A8, ts4_lua_key3_valid_888063B0, int, ts4_get_u32_off0_8822AFE8)

/* 0x88807200: u32 store, skipped when the resolved key is unset. */
int ts4_script_key_set_u32chk_88807200(void *self, Q5sNmo36SkArgs *a)
{
    Q5sNmo36SkFrame *fr = a->ctx->frame;
    (void)self;
    if (lib3_lua_type_88822738(fr->L, 1) == 5 && lib3_lua_type_88822738(fr->L, 2) == 3) {
        Q5sNmo36SkKey r;
        u8 ok;
        {
            Q5sNmo36SkHead h;
            Q5sNmo36SkObj o;
            h.f = fr; r.p = 0; r.q = 0; r.limit = 0xFFFFF; h.idx = 1;
            ok = ts4_lua_key3_valid_888063B0(ts4_if_call_seq_u32_off8_88837608(&o, &h), &r);
        }
        if (ok && !q5s_nmo36_key_unset(&r)) {
            u32 v = (u32)ts4_lua_tonumber_88822420(fr->L, 2);
            ts4_get_u32_off0_8822AFE8(&r, &v);
        }
    }
    return 0;
}

/* 0x888077C8: s8 written through the key sink's vtable slot 10 (mode 1); converted before the call. */
int ts4_script_key_set_s8_888077C8(void *self, Q5sNmo36SkArgs *a)
{
    Q5sNmo36SkFrame *fr = a->ctx->frame;
    (void)self;
    if (lib3_lua_type_88822738(fr->L, 1) == 5 && lib3_lua_type_88822738(fr->L, 2) == 3) {
        Q5sNmo36SkKey r;
        u8 ok;
        {
            Q5sNmo36SkHead h;
            Q5sNmo36SkObj o;
            h.f = fr; r.p = 0; r.q = 0; r.limit = 0xFFFFF; h.idx = 1;
            ok = ts4_lua_key3_valid_888063B0(ts4_if_call_seq_u32_off8_88837608(&o, &h), &r);
        }
        if (ok) {
            signed char v = (signed char)ts4_lua_tonumber_88822420(fr->L, 2);
            *(signed char *)((Q5sNmo36SkRead)((Q5sNmo36SkSink *)r.p)->vt[10])((Q5sNmo36SkSink *)r.p, &r, r.limit, 1) = v;
        }
    }
    return 0;
}

/* 0x88807488: u16 written through vtable slot 10 (mode 2); the double is kept in f31 and converted after the call. */
int ts4_script_key_set_u16_88807488(void *self, Q5sNmo36SkArgs *a)
{
    Q5sNmo36SkFrame *fr = a->ctx->frame;
    (void)self;
    if (lib3_lua_type_88822738(fr->L, 1) == 5 && lib3_lua_type_88822738(fr->L, 2) == 3) {
        Q5sNmo36SkKey r;
        u8 ok;
        {
            Q5sNmo36SkHead h;
            Q5sNmo36SkObj o;
            h.f = fr; r.p = 0; r.q = 0; r.limit = 0xFFFFF; h.idx = 1;
            ok = ts4_lua_key3_valid_888063B0(ts4_if_call_seq_u32_off8_88837608(&o, &h), &r);
        }
        if (ok) {
            double d = ts4_lua_tonumber_88822420(fr->L, 2);
            *(unsigned short *)((Q5sNmo36SkRead)((Q5sNmo36SkSink *)r.p)->vt[10])((Q5sNmo36SkSink *)r.p, &r, r.limit, 2) = (unsigned short)d;
        }
    }
    return 0;
}

/* 0x88807F90 / 0x888080E8: u32 handed to handle slot 0x6C / 0x64. The value is declared ahead of the key so
   it sits at 0x50 (head 0x58, key 0x60). */
#define Q5S_NMO36_HANDLE_SETTER(NAME, SET) \
int NAME(void *self, Q5sNmo36SkArgs *a) \
{ \
    Q5sNmo36SkFrame *fr = a->ctx->frame; \
    (void)self; \
    if (lib3_lua_type_88822738(fr->L, 1) == 5 && lib3_lua_type_88822738(fr->L, 2) == 3) { \
        u32 v; \
        Q5sNmo36SkKey r; \
        u8 ok; \
        { \
            Q5sNmo36SkHead h; \
            Q5sNmo36SkObj o; \
            h.f = fr; r.p = 0; r.q = 0; r.limit = 0xFFFFF; h.idx = 1; \
            ok = ts4_lua_key3_valid_alt_88806428(ts4_if_call_seq_u32_off8_88837608(&o, &h), &r); \
        } \
        if (ok) { \
            v = (u32)ts4_lua_tonumber_88822420(fr->L, 2); \
            SET(&r, &v); \
        } \
    } \
    return 0; \
}
Q5S_NMO36_HANDLE_SETTER(ts4_script_handle_set_6c_88807F90, ts4_handle_fwd_slot6c_8860A988)
Q5S_NMO36_HANDLE_SETTER(ts4_script_handle_set_64_888080E8, ts4_handle_fwd_slot64_8860AAB0)
