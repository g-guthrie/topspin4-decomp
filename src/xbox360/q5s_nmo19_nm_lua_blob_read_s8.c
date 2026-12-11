/* Swing_DLL.xex 0x881B26C8 (size 0x140): Lua binding that reads one signed
 * byte from the blob argument at stack index 1 (lua type 5 = table) and pushes
 * it as a number through ts4_call_seq_u32_off0_881B1B08.
 * The byte is fetched through the stream vtable: can_map (slot 0x30) decides
 * between map (slot 0x24) and read (slot 0x38). The read path passes a
 * temporary tag object whose vtable is lbl_880F31D8 and is reset to
 * lbl_880D19F0 afterwards.
 * Matching notes: the reader locals are two separate objects ({frame, idx}
 * and {stream, pos, q}) so that the {L, idx} out slot of 881B1B08 can reuse
 * the head slot at 0x58. The nested `if (...) { ... return 1; } return 0;`
 * shape with a goto gives the single shared `li r3,0` tail.
 * Check: tools/fn_check_ltcg.py src/xbox360/q5s_nmo19_nm_lua_blob_read_s8.c
 *        ts4_lua_blob_read_s8_881B26C8=0x881B26C8 --flags /Oc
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
extern void *lbl_880D19F0[];
extern int lib3_lua_type_88822738(lua_State *L, int idx);
extern Q5sNmo19LbObj *ts4_if_call_seq_u32_off8_88837608(Q5sNmo19LbObj *out, Q5sNmo19LbHead *r);
extern u8 ts4_lua_key3_valid_888063B0(Q5sNmo19LbObj *o, Q5sNmo19LbStream **p);
extern Q5sNmo19LbStk *ts4_call_seq_u32_off0_881B1B08(Q5sNmo19LbStk *out, Q5sNmo19LbArgs *a, double v);

int ts4_lua_blob_read_s8_881B26C8(Q5sNmo19LbArgs *a)
{
    Q5sNmo19LbFrame *fr = a->ctx->frame;
    if (lib3_lua_type_88822738(fr->L, 1) == 5) {
        signed char v;
        {
            Q5sNmo19LbHead h;
            Q5sNmo19LbTail r;
            Q5sNmo19LbObj o;
            struct { signed char c; void *volatile tag; } t;
            h.f = fr; r.stream = 0; r.q = 0; r.pos = 0xFFFFF; h.idx = 1;
            if (!ts4_lua_key3_valid_888063B0(ts4_if_call_seq_u32_off8_88837608(&o, &h), &r.stream))
                goto fail;
            if (r.stream->vt->can_map(r.stream, r.pos, 0x14) == 0) {
                t.tag = lbl_880F31D8;
                r.stream->vt->read(r.stream, &r.stream, r.pos, &t.c, 1, (void *)&t.tag);
                t.tag = lbl_880D19F0;
                v = t.c;
            } else {
                v = *(signed char *)r.stream->vt->map(r.stream, &r.stream, r.pos, 1);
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
