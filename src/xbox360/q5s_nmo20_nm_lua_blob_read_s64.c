/* Swing_DLL.xex 0x881B2808 (size 0x140): Lua binding that reads one signed
 * 64-bit integer from the blob argument at stack index 1 (lua type 5) and
 * pushes it as a number through ts4_call_seq_u32_off0_881B1B08. Sibling of
 * ts4_lua_blob_read_s8_881B26C8 (can_map / map / read stream vtable slots).
 * Matching notes: the reader head {frame, idx}, the int64 value and the
 * {L, idx} out struct share stack slot 0x58; that is reproduced by one union
 * holding all three at the outer scope (a separate v or a head-only union
 * puts the out struct in the read-buffer slot 0x60).
 * The fn_ name is kept because fk2_006.c refers to it.
 * Check: tools/fn_check_ltcg.py src/xbox360/q5s_nmo20_nm_lua_blob_read_s64.c
 *        fn_881B2808=0x881B2808 --flags /Oc
 */
typedef unsigned int u32;
typedef unsigned char u8;
typedef long long s64;
typedef struct lua_State lua_State;
typedef struct Q5sNmo20LbFrame { lua_State *L; } Q5sNmo20LbFrame;
typedef struct Q5sNmo20LbCtx { char pad[0x6C]; Q5sNmo20LbFrame *frame; } Q5sNmo20LbCtx;
typedef struct Q5sNmo20LbArgs { Q5sNmo20LbCtx *ctx; } Q5sNmo20LbArgs;
struct Q5sNmo20LbStream;
typedef struct Q5sNmo20LbStreamVt {
    void *s[9];
    void *(*map)(struct Q5sNmo20LbStream *, void *, u32, u32);
    void *s2[2];
    u8 (*can_map)(struct Q5sNmo20LbStream *, u32, u32);
    void *s3;
    void (*read)(struct Q5sNmo20LbStream *, void *, u32, void *, u32, void *);
} Q5sNmo20LbStreamVt;
typedef struct Q5sNmo20LbStream { const Q5sNmo20LbStreamVt *vt; } Q5sNmo20LbStream;
typedef struct Q5sNmo20LbReader {
    Q5sNmo20LbFrame *f;
    int idx;
    Q5sNmo20LbStream *stream;
    u32 pos;
    int q;
} Q5sNmo20LbReader;
typedef struct Q5sNmo20LbHead { Q5sNmo20LbFrame *f; int idx; } Q5sNmo20LbHead;
typedef struct Q5sNmo20LbTail { Q5sNmo20LbStream *stream; u32 pos; int q; } Q5sNmo20LbTail;
typedef struct Q5sNmo20LbObj { int w[8]; } Q5sNmo20LbObj;
typedef struct Q5sNmo20LbStk { void *L; int idx; } Q5sNmo20LbStk;
extern void *lbl_880F31D8[];
extern void *lbl_880D6200[];
extern void *lbl_880D19F0[];
extern int lib3_lua_type_88822738(lua_State *L, int idx);
extern Q5sNmo20LbObj *ts4_if_call_seq_u32_off8_88837608(Q5sNmo20LbObj *out, Q5sNmo20LbHead *r);
extern u8 ts4_lua_key3_valid_888063B0(Q5sNmo20LbObj *o, Q5sNmo20LbStream **p);
extern Q5sNmo20LbStk *ts4_call_seq_u32_off0_881B1B08(Q5sNmo20LbStk *out, Q5sNmo20LbArgs *a, double v);

int fn_881B2808(Q5sNmo20LbArgs *a)
{
    Q5sNmo20LbFrame *fr = a->ctx->frame;
    if (lib3_lua_type_88822738(fr->L, 1) == 5) {
        union { Q5sNmo20LbHead h; Q5sNmo20LbStk s; s64 v; } u;
        {
            Q5sNmo20LbTail r;
            Q5sNmo20LbObj o;
            void *volatile tag;
            s64 c;
            u.h.f = fr; r.stream = 0; r.q = 0; r.pos = 0xFFFFF; u.h.idx = 1;
            if (!ts4_lua_key3_valid_888063B0(ts4_if_call_seq_u32_off8_88837608(&o, &u.h), &r.stream))
                goto fail;
            if (r.stream->vt->can_map(r.stream, r.pos, 0x10) == 0) {
                tag = lbl_880D6200;
                r.stream->vt->read(r.stream, &r.stream, r.pos, &c, 8, (void *)&tag);
                tag = lbl_880D19F0;
                u.v = c;
            } else {
                u.v = *(s64 *)r.stream->vt->map(r.stream, &r.stream, r.pos, 8);
            }
        }
        ts4_call_seq_u32_off0_881B1B08(&u.s, a, (double)u.v);
        return 1;
    }
fail:
    return 0;
}
