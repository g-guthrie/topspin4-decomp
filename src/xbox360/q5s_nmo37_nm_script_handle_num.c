/* Script handle wrapper with a numeric argument (Swing_DLL.xex 0x8880B388): Lua arg 1 must be a table and arg 2
   a number; arg 1 resolves to a 12-byte key {p, limit, q} (limit preset 0xFFFFF) through
   ts4_if_call_seq_u32_off8_88837608 plus the alt key3 validator, then the converted arg 2 (u32, fctidz) is
   forwarded with the key, wrapped into a script ref and pushed. Returns 1 on success, 0 otherwise.
   Layout lever (nmo37): n lives in the outer if-scope (own slot 0x50) while the head and the pushed result
   each sit in their own closed block, so the head, the fctidz temp and the push target all share 0x58
   (frame 0xe0). /Oc. */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct lua_State lua_State;
typedef struct Q5sNmo37HwFrame { lua_State *L; } Q5sNmo37HwFrame;
typedef struct Q5sNmo37HwCtx { char pad[0x6C]; Q5sNmo37HwFrame *frame; } Q5sNmo37HwCtx;
typedef struct Q5sNmo37HwArgs { Q5sNmo37HwCtx *ctx; } Q5sNmo37HwArgs;
typedef struct Q5sNmo37HwHead { Q5sNmo37HwFrame *f; int idx; } Q5sNmo37HwHead;
typedef struct Q5sNmo37HwKey { void *p; u32 limit; int q; } Q5sNmo37HwKey;
typedef struct Q5sNmo37HwObj { int w[8]; } Q5sNmo37HwObj;
typedef struct Q5sNmo37HwRef { u32 w0, w1, w2, w3, w4, w5, w6, w7; } Q5sNmo37HwRef;

extern int lib3_lua_type_88822738(lua_State *L, int idx);
extern Q5sNmo37HwObj *ts4_if_call_seq_u32_off8_88837608(Q5sNmo37HwObj *out, void *r);
extern u8 ts4_lua_key3_valid_alt_88806428(Q5sNmo37HwObj *o, Q5sNmo37HwKey *k);
extern void ts4_if_call_seq_fn_888380A8_881B25F0(void *self, Q5sNmo37HwKey *k, Q5sNmo37HwRef *out);
extern void *ts4_call_seq_u32_off18_88837CB0(void *out, Q5sNmo37HwRef *r);
extern void ts4_lua_ref_reset_881B19A0(Q5sNmo37HwRef *r);
extern double ts4_lua_tonumber_88822420(lua_State *L, int idx);
extern Q5sNmo37HwKey *ts4_handle_forward_88150770(Q5sNmo37HwKey *out, Q5sNmo37HwKey *k, u32 *n);

int ts4_script_handle_wrap_num_8880B388(void *self, Q5sNmo37HwArgs *a)
{
    Q5sNmo37HwFrame *fr = a->ctx->frame;
    if (lib3_lua_type_88822738(fr->L, 1) == 5 && lib3_lua_type_88822738(fr->L, 2) == 3) {
        Q5sNmo37HwKey k;
        Q5sNmo37HwObj o;
        int ok;
        u32 n;
        {
            Q5sNmo37HwHead h;
            h.f = fr; k.p = 0; k.q = 0; k.limit = 0xFFFFF; h.idx = 1;
            ok = ts4_lua_key3_valid_alt_88806428(ts4_if_call_seq_u32_off8_88837608(&o, &h), &k);
        }
        if (ok) {
            Q5sNmo37HwKey x;
            Q5sNmo37HwRef ref;
            ref.w0 = 0; ref.w1 = 0; ref.w6 = 0; ref.w2 = 0; ref.w4 = 0;
            n = (u32)ts4_lua_tonumber_88822420(fr->L, 2);
            ts4_handle_forward_88150770(&x, &k, &n);
            ts4_if_call_seq_fn_888380A8_881B25F0(self, &x, &ref);
            { Q5sNmo37HwHead out; ts4_call_seq_u32_off18_88837CB0(&out, &ref); }
            ts4_lua_ref_reset_881B19A0(&ref);
            return 1;
        }
    }
    return 0;
}
