/* nearmiss: 1 off; blocker: out slot of ts4_call_seq_u32_off0_881B1B08 lands at 0x60 instead of 0x58
 * nmo19 2026-12-02: fn_881B2808 (size 0x140), the int64 sibling of
 * ts4_lua_blob_read_s8_881B26C8 (src/xbox360/q5s_nmo19_nm_lua_blob_read_s8.c).
 * Check: tools/fn_check_ltcg.py src/xbox360/drafts/q5s_nmo19_881B2808_nearmiss.c fn_881B2808=0x881B2808 --flags /Oc
 * Only diff: `addi r3,r1,0x58` (target) vs 0x60 for the {L,idx} out struct.
 * The target std's the int64 into 0x58 in both branches (fcfid temp / v home),
 * and the out struct shares that slot; here it takes the c (read buffer) slot.
 * Tried, no change (still 1 off): all 120 declaration orders of the reader
 * block; v declared at function scope; v in an inner block with a double d
 * outside; forceinline getter with __int64 *out; c = map value then v = c;
 * /O2. Worse: s at if-scope (10 off), s at function scope (10), &v as out
 * (14), double v per branch (size 0x134/0x138), struct return by value
 * (8-byte -> r3 return, 12-byte -> slot 0x68), flat single scope (18),
 * /Os /O1 (58).
 */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct lua_State lua_State;
typedef struct Q5sNmo19LbFrame { lua_State *L; } Q5sNmo19LbFrame;
typedef struct Q5sNmo19LbCtx { char pad[0x6C]; Q5sNmo19LbFrame *frame; } Q5sNmo19LbCtx;
typedef struct Q5sNmo19LbArgs { Q5sNmo19LbCtx *ctx; } Q5sNmo19LbArgs;
struct Q5sNmo19LbStream;
typedef struct Q5sNmo19LbStreamVt {
    void *s[9];
    void *(*map)(struct Q5sNmo19LbStream *, void *, u32, u32);
    void *s2[2];
    u8 (*can_map)(struct Q5sNmo19LbStream *, u32, u32);
    void *s3;
    void (*read)(struct Q5sNmo19LbStream *, void *, u32, void *, u32, void *);
} Q5sNmo19LbStreamVt;
typedef struct Q5sNmo19LbStream { const Q5sNmo19LbStreamVt *vt; } Q5sNmo19LbStream;
typedef struct Q5sNmo19LbReader {
    Q5sNmo19LbFrame *f;
    int idx;
    Q5sNmo19LbStream *stream;
    u32 pos;
    int q;
} Q5sNmo19LbReader;
typedef struct Q5sNmo19LbHead { Q5sNmo19LbFrame *f; int idx; } Q5sNmo19LbHead;
typedef struct Q5sNmo19LbTail { Q5sNmo19LbStream *stream; u32 pos; int q; } Q5sNmo19LbTail;
typedef struct Q5sNmo19LbObj { int w[8]; } Q5sNmo19LbObj;
typedef struct Q5sNmo19LbStk { void *L; int idx; } Q5sNmo19LbStk;
extern void *lbl_880F31D8[];
extern void *lbl_880D6200[];
extern void *lbl_880D19F0[];
extern int lib3_lua_type_88822738(lua_State *L, int idx);
extern Q5sNmo19LbObj *ts4_if_call_seq_u32_off8_88837608(Q5sNmo19LbObj *out, Q5sNmo19LbHead *r);
extern u8 fn_888063B0(Q5sNmo19LbObj *o, Q5sNmo19LbStream **p);
extern Q5sNmo19LbStk *ts4_call_seq_u32_off0_881B1B08(Q5sNmo19LbStk *out, Q5sNmo19LbArgs *a, double v);

int fn_881B2808(Q5sNmo19LbArgs *a)
{
    Q5sNmo19LbFrame *fr = a->ctx->frame;
    if (lib3_lua_type_88822738(fr->L, 1) == 5) {
        __int64 v;
        {
            Q5sNmo19LbHead h;
            Q5sNmo19LbTail r;
            Q5sNmo19LbObj o;
            void *volatile tag;
            __int64 c;
            h.f = fr; r.stream = 0; r.q = 0; r.pos = 0xFFFFF; h.idx = 1;
            if (!fn_888063B0(ts4_if_call_seq_u32_off8_88837608(&o, &h), &r.stream))
                goto fail;
            if (r.stream->vt->can_map(r.stream, r.pos, 0x10) == 0) {
                tag = lbl_880D6200;
                r.stream->vt->read(r.stream, &r.stream, r.pos, &c, 8, (void *)&tag);
                tag = lbl_880D19F0;
                v = c;
            } else {
                v = *(__int64 *)r.stream->vt->map(r.stream, &r.stream, r.pos, 8);
            }
        }
        {
            Q5sNmo19LbStk s;
            ts4_call_seq_u32_off0_881B1B08(&s, a, (double)v);
        }
        return 1;
    }
fail:
    return 0;
}
