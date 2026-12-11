/* nearmiss: 8 off; target keeps t/mode/async in r28/r27/r26 (6 saved GPRs); MSVC assigns mode r28, async r27 and moves t into r30 after the call. Same blocker as sisters 0x88888da8/0x88888e40/0x88888ee8/0x88888cf8 (drafts/q5s_input_88888da8_nearmiss.c); perm_auto --targeted 141 candidates no gain. Odds improve once the string type (Q5sStr / fn_88163300 return) is the shared ts4 text type with a real dtor, which changes temp lifetime and allocation. LTCG contexts: me_ts4_text_construct_cstr_88152D58.c, me_ts4_text_concat_88163300.c, flags(/Ob1):fk_000.c, cx26_core_b.c, pr3_file_io.c, pp1_pool_primer.c */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sStr { char *b; char *e; char *c; } Q5sStr;
typedef struct Q5sStr16 { char *b; char *e; char *c; void *alloc; } Q5sStr16;
typedef struct Q5sEngine { char pad[0x2a4]; void *queue; } Q5sEngine;
extern Q5sEngine *lbl_88D45B1C;
typedef struct Q5sRemoteFs { char pad[0x1c]; void *fs; char pad20[8]; Q5sStr prefix; } Q5sRemoteFs;
extern void ts4_assign_formatted_text(void *dst, void *src);
extern Q5sStr *fn_88163300(Q5sStr *out, const Q5sStr *a, const Q5sStr *b);
extern void *ts4_if_call_seq_u32_off0_8816D140(Q5sStr *self, Q5sStr *s);
extern void ts4_destroy_owned_object(void *obj);
extern void **ts4_io_open_request_88630F80(void **out, void *queue, void *fs, const char *path, u32 mode, u8 async);
typedef struct Q5sReq { void *p; } Q5sReq;

Q5sReq *fn_88889160(Q5sReq *out, Q5sRemoteFs *self, void *path, u32 mode, u8 async)
{
    out->p = 0;
    if (lbl_88D45B1C->queue && self->fs) {
        Q5sStr tmp, joined;
        Q5sStr conv;
        void *res;
        char *t;
        ts4_assign_formatted_text(&tmp, path);
        ts4_if_call_seq_u32_off0_8816D140(&conv, fn_88163300(&joined, &self->prefix, &tmp));
        ts4_destroy_owned_object(joined.b);
        ts4_destroy_owned_object(tmp.b);
        t = conv.b;
        out->p = *ts4_io_open_request_88630F80(&res, lbl_88D45B1C->queue, self->fs, t, mode, async);
        ts4_destroy_owned_object(t);
    }
    return out;
}
