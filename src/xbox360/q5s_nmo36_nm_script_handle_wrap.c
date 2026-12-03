/* Script handle wrappers (Swing_DLL.xex 0x8880A3A8, 0x8880A748, 0x8880AF48, 0x8880B0F0): Lua arg 1 resolves to a
   12-byte data key (limit preset 0xFFFFF) through ts4_if_call_seq_u32_off8_88837608 plus a key3 validator; the key
   is forwarded to a handle key, wrapped by self into a fresh 0x20-byte script ref (words 0, 1, 6, 2, 4 cleared in
   that order) and pushed via ts4_call_seq_u32_off18_88837CB0 into the head slot, then the ref is released.
   Layout lever (nmo36): separate 8-byte head (0x50), key (0x58) and forwarded key (0x68) rather than a combined
   0x14 reader. /Oc. */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct lua_State lua_State;
typedef struct Q5sNmo36HwFrame { lua_State *L; } Q5sNmo36HwFrame;
typedef struct Q5sNmo36HwCtx { char pad[0x6C]; Q5sNmo36HwFrame *frame; } Q5sNmo36HwCtx;
typedef struct Q5sNmo36HwArgs { Q5sNmo36HwCtx *ctx; } Q5sNmo36HwArgs;
typedef struct Q5sNmo36HwHead { Q5sNmo36HwFrame *f; int idx; } Q5sNmo36HwHead;
typedef struct Q5sNmo36HwKey { void *p; u32 limit; int q; } Q5sNmo36HwKey;
typedef struct Q5sNmo36HwObj { int w[8]; } Q5sNmo36HwObj;
typedef struct Q5sNmo36HwRef { u32 w0, w1, w2, w3, w4, w5, w6, w7; } Q5sNmo36HwRef;

extern int lib3_lua_type_88822738(lua_State *L, int idx);
extern Q5sNmo36HwObj *ts4_if_call_seq_u32_off8_88837608(Q5sNmo36HwObj *out, void *r);
extern u8 ts4_lua_key3_valid_888063B0(Q5sNmo36HwObj *o, Q5sNmo36HwKey *k);
extern u8 ts4_lua_key3_valid_alt_88806428(Q5sNmo36HwObj *o, Q5sNmo36HwKey *k);
extern Q5sNmo36HwKey *ts4_handle_forward_id_88611560(Q5sNmo36HwKey *out, Q5sNmo36HwKey *k);
extern Q5sNmo36HwKey *ts4_handle_forward0_88610948(Q5sNmo36HwKey *out, Q5sNmo36HwKey *k);
extern Q5sNmo36HwKey *ts4_handle_forward0_88610AC8(Q5sNmo36HwKey *out, Q5sNmo36HwKey *k);
extern Q5sNmo36HwKey *ts4_handle_forward0_886107F8(Q5sNmo36HwKey *out, Q5sNmo36HwKey *k);
extern void ts4_if_call_seq_fn_888380A8_881B25F0(void *self, Q5sNmo36HwKey *k, Q5sNmo36HwRef *out);
extern void ts4_if_call_seq_fn_888380A8_881B2518(void *self, Q5sNmo36HwKey *k, Q5sNmo36HwRef *out);
extern void *ts4_call_seq_u32_off18_88837CB0(void *out, Q5sNmo36HwRef *r);
extern void ts4_lua_ref_reset_881B19A0(Q5sNmo36HwRef *r);

#define Q5S_NMO36_HANDLE_WRAP(NAME, VALID, FWD, WRAP) \
int NAME(void *self, Q5sNmo36HwArgs *a) \
{ \
    Q5sNmo36HwFrame *fr = a->ctx->frame; \
    Q5sNmo36HwHead h; \
    Q5sNmo36HwKey k; \
    Q5sNmo36HwKey x; \
    Q5sNmo36HwRef ref; \
    Q5sNmo36HwObj o; \
    if (lib3_lua_type_88822738(fr->L, 1) != 5) return 0; \
    h.f = fr; k.p = 0; k.q = 0; k.limit = 0xFFFFF; h.idx = 1; \
    if (!VALID(ts4_if_call_seq_u32_off8_88837608(&o, &h), &k)) return 0; \
    FWD(&x, &k); \
    ref.w0 = 0; ref.w1 = 0; ref.w6 = 0; ref.w2 = 0; ref.w4 = 0; \
    WRAP(self, &x, &ref); \
    ts4_call_seq_u32_off18_88837CB0(&h, &ref); \
    ts4_lua_ref_reset_881B19A0(&ref); \
    return 1; \
}
Q5S_NMO36_HANDLE_WRAP(ts4_script_handle_wrap_id_8880A3A8, ts4_lua_key3_valid_888063B0, ts4_handle_forward_id_88611560, ts4_if_call_seq_fn_888380A8_881B25F0)
Q5S_NMO36_HANDLE_WRAP(ts4_script_handle_wrap_948_8880A748, ts4_lua_key3_valid_alt_88806428, ts4_handle_forward0_88610948, ts4_if_call_seq_fn_888380A8_881B2518)
Q5S_NMO36_HANDLE_WRAP(ts4_script_handle_wrap_ac8_8880AF48, ts4_lua_key3_valid_alt_88806428, ts4_handle_forward0_88610AC8, ts4_if_call_seq_fn_888380A8_881B2518)
Q5S_NMO36_HANDLE_WRAP(ts4_script_handle_wrap_7f8_8880B0F0, ts4_lua_key3_valid_alt_88806428, ts4_handle_forward0_886107F8, ts4_if_call_seq_fn_888380A8_881B25F0)
