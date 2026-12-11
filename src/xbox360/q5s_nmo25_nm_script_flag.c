/* Script handlers (cx35 family) that look up a named script object and set
 * fields on its sub-object, then release the name string inline.
 * Route: ltcg, /Oc.
 * Levers:
 *  - ts4_script_string_equals is declared returning a byte: the target keeps
 *    the result with `mr r30,r3` and no clrlwi.
 *  - The name temporary is `char *volatile` (gives the `mr r11,r10` after the
 *    interlocked decrement).
 *  - fn_8818EB10 must NOT be declared noalias here (it changes the name slot
 *    handling: 0x887A9CC8, which needs it, lives in q5s_nmo25_nm_script_text_set.c). */
#include "fam4_refstr.h"

typedef unsigned int q5s_nmo25_sf_u32;
typedef unsigned char q5s_nmo25_sf_u8;

#ifdef _MSC_VER
#define Q5S_NMO25_SF_INL static __forceinline
#define Q5S_NMO25_SF_NOALIAS __declspec(noalias)
#else
#define Q5S_NMO25_SF_INL static inline __attribute__((unused))
#define Q5S_NMO25_SF_NOALIAS
#endif

typedef struct Q5sNmo25SfVal {
    int type;
    q5s_nmo25_sf_u32 reserved;
    union { int integer; double number; } value;
    q5s_nmo25_sf_u8 pad[0x28];
} Q5sNmo25SfVal;

typedef struct Q5sNmo25SfArgs {
    q5s_nmo25_sf_u8 reserved[0x380];
    Q5sNmo25SfVal *items;
    q5s_nmo25_sf_u32 count;
} Q5sNmo25SfArgs;

typedef struct Q5sNmo25SfCtx {
    q5s_nmo25_sf_u8 reserved[4];
    q5s_nmo25_sf_u32 self;
    q5s_nmo25_sf_u8 reserved2[8];
    Q5sNmo25SfArgs *args;
} Q5sNmo25SfCtx;

typedef struct Q5sNmo25SfSub {
    q5s_nmo25_sf_u8 pad[0x28];
    q5s_nmo25_sf_u8 b28, b29, b2a;       /* +0x28..0x2A */
    q5s_nmo25_sf_u8 pad2b;
    char *text2c;                        /* +0x2C */
    q5s_nmo25_sf_u8 pad30[0x44 - 0x30];
    char *text44;                        /* +0x44 */
    int pending;                         /* +0x48 */
    q5s_nmo25_sf_u8 pad4c[0x70 - 0x4C];
    q5s_nmo25_sf_u32 state;              /* +0x70 */
    q5s_nmo25_sf_u8 pad74[0x82 - 0x74];
    q5s_nmo25_sf_u8 flag82;              /* +0x82 */
} Q5sNmo25SfSub;

typedef struct Q5sNmo25SfObj {
    q5s_nmo25_sf_u8 pad[0x28];
    Q5sNmo25SfSub *sub;                  /* +0x28 */
} Q5sNmo25SfObj;

extern Q5sNmo25SfVal *g_ts4_default_script_value;
extern char g_ts4_true_string[];
extern q5s_nmo25_sf_u32 lbl_88C6CBEC;
extern void fn_8818EB10(char **out, void *src);
extern Q5sNmo25SfObj **fn_881FFA10(void **h, q5s_nmo25_sf_u32 self, char **name, q5s_nmo25_sf_u32 one);
extern void ts4_if_atomic_interlocked_dec_881876D0(void *h);
extern q5s_nmo25_sf_u8 ts4_script_string_equals(const void *a, const void *b);
extern void ts4_if_call_seq_u32_off70_887961A0(Q5sNmo25SfSub *o, q5s_nmo25_sf_u32 seq, int arg);
extern void fn_88799490(Q5sNmo25SfSub *o, int arg);

Q5S_NMO25_SF_INL Q5sNmo25SfVal *q5s_nmo25_sf_arg_at(Q5sNmo25SfArgs *a, q5s_nmo25_sf_u32 i)
{
    if (a->count > i) return &a->items[i];
    return g_ts4_default_script_value;
}

/* 0x887A8AB0: obj(arg0)->sub->flag82 = (arg1 == "true"); then re-apply its state. */
q5s_nmo25_sf_u32 ts4_script_obj_set_flag82_887A8AB0(Q5sNmo25SfCtx *c)
{
    char *volatile name; void *h; Q5sNmo25SfSub *o; q5s_nmo25_sf_u8 b;
    fn_8818EB10((char **)&name, q5s_nmo25_sf_arg_at(c->args, 0)->pad);
    b = ts4_script_string_equals(q5s_nmo25_sf_arg_at(c->args, 1)->pad, g_ts4_true_string);
    o = (*fn_881FFA10(&h, c->self, (char **)&name, 1))->sub;
    if (h) { ts4_if_atomic_interlocked_dec_881876D0(h); h = 0; }
    o->flag82 = b;
    ts4_if_call_seq_u32_off70_887961A0(o, o->state, 1);
    ts4_str_release(name);
    return 0;
}

/* 0x887A8FB0: as 0x887A8AB0, then restart (pending == 0) or switch to the idle state. */
q5s_nmo25_sf_u32 ts4_script_obj_set_flag82_restart_887A8FB0(Q5sNmo25SfCtx *c)
{
    char *volatile name; void *h; Q5sNmo25SfSub *o; q5s_nmo25_sf_u8 b;
    fn_8818EB10((char **)&name, q5s_nmo25_sf_arg_at(c->args, 0)->pad);
    b = ts4_script_string_equals(q5s_nmo25_sf_arg_at(c->args, 1)->pad, g_ts4_true_string);
    o = (*fn_881FFA10(&h, c->self, (char **)&name, 1))->sub;
    if (h) { ts4_if_atomic_interlocked_dec_881876D0(h); h = 0; }
    o->flag82 = b;
    ts4_if_call_seq_u32_off70_887961A0(o, o->state, 1);
    if (o->pending == 0)
        fn_88799490(o, 1);
    else
        ts4_if_call_seq_u32_off70_887961A0(o, lbl_88C6CBEC, 1);
    ts4_str_release(name);
    return 0;
}
