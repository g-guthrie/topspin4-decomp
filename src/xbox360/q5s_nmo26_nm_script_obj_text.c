/* 0x887A9B38: Lua handler: look up the named script object (arg0 string,
 * fn_881FFA10 on ctx->self), then on its sub-object (+0x28): save the text
 * (+0x38) into +0x50, set +0x38 from the arg1 C string (built as a Text
 * temporary through ts4_assign_formatted_text and destroyed after the
 * assign), store flag29 = (arg2 == "true"), flag2A = (arg3 == "true"),
 * active (+0x28) = 1, and release the name. Returns 0.
 * Route: ltcg, /Oc.
 * Levers: (1) the Text temporary is the real 12-byte {p, last, end} struct
 * (a char * temp gives the wrong slots and a 0x10-smaller frame);
 * (2) the object pointer is kept as `obj = *fn_881FFA10(...)` and ->sub is
 * read after the handle drop; (3) the name pointer is read into a block local
 * before the byte stores; (4) ts4_script_string_equals is declared returning
 * u8 and the flags are u8 locals: with u32 the release used r5/r6 instead of
 * r7/r8 (5 off).
 * Check: work/q5/tmp_nm/nmo26/chk.sh <src> ts4_script_obj_set_text_flags_887A9B38=0x887A9B38 --flags "/Oc"
 */
#include "fam4_refstr.h"

typedef unsigned int q5s_nmo26_sx_u32;
typedef unsigned char q5s_nmo26_sx_u8;

#ifdef _MSC_VER
#define Q5S_NMO26_SX_INL static __forceinline
#else
#define Q5S_NMO26_SX_INL static inline __attribute__((unused))
#endif

typedef struct Q5sNmo26SxVal {
    int type;
    q5s_nmo26_sx_u32 reserved;
    union { int integer; double number; } value;
    q5s_nmo26_sx_u8 pad[0x28];
} Q5sNmo26SxVal;

typedef struct Q5sNmo26SxArgs {
    q5s_nmo26_sx_u8 reserved[0x380];
    Q5sNmo26SxVal *items;
    q5s_nmo26_sx_u32 count;
} Q5sNmo26SxArgs;

typedef struct Q5sNmo26SxCtx {
    q5s_nmo26_sx_u8 reserved[4];
    q5s_nmo26_sx_u32 self;
    q5s_nmo26_sx_u8 reserved2[8];
    Q5sNmo26SxArgs *args;
} Q5sNmo26SxCtx;

typedef struct Q5sNmo26SxSub {
    q5s_nmo26_sx_u8 pad[0x28];
    q5s_nmo26_sx_u8 active;              /* +0x28 */
    q5s_nmo26_sx_u8 flag29;              /* +0x29 */
    q5s_nmo26_sx_u8 flag2a;              /* +0x2A */
    q5s_nmo26_sx_u8 pad2b[0x38 - 0x2B];
    char *text;                          /* +0x38 */
    q5s_nmo26_sx_u8 pad3c[0x50 - 0x3C];
    char *prev;                          /* +0x50 */
} Q5sNmo26SxSub;

typedef struct Q5sNmo26SxObj {
    q5s_nmo26_sx_u8 pad[0x28];
    Q5sNmo26SxSub *sub;                  /* +0x28 */
} Q5sNmo26SxObj;

extern Q5sNmo26SxVal *g_ts4_default_script_value;
extern void fn_8818EB10(char **out, void *src);
extern Q5sNmo26SxObj **fn_881FFA10(void **h, q5s_nmo26_sx_u32 self, char **name, q5s_nmo26_sx_u32 one);
extern void ts4_if_atomic_interlocked_dec_881876D0(void *h);
extern char g_ts4_true_string[];
extern q5s_nmo26_sx_u8 ts4_script_string_equals(void *value, const void *key);
extern void ts4_string_assign_string_88150600(char **dst, char **src);
extern void ts4_assign_formatted_text(char **dst, const char *src);
extern void ts4_destroy_owned_object(void *p);

Q5S_NMO26_SX_INL Q5sNmo26SxVal *q5s_nmo26_sx_arg_at(Q5sNmo26SxArgs *a, q5s_nmo26_sx_u32 i)
{
    if (a->count > i) return &a->items[i];
    return g_ts4_default_script_value;
}

q5s_nmo26_sx_u32 ts4_script_obj_set_text_flags_887A9B38(Q5sNmo26SxCtx *c)
{
    char *name; void *h; Q5sNmo26SxObj *obj; Q5sNmo26SxSub *o; const char *text;
    q5s_nmo26_sx_u8 a, b;
    fn_8818EB10(&name, q5s_nmo26_sx_arg_at(c->args, 0)->pad);
    text = *(const char **)q5s_nmo26_sx_arg_at(c->args, 1)->pad;
    a = ts4_script_string_equals(q5s_nmo26_sx_arg_at(c->args, 2)->pad, g_ts4_true_string);
    b = ts4_script_string_equals(q5s_nmo26_sx_arg_at(c->args, 3)->pad, g_ts4_true_string);
    obj = *fn_881FFA10(&h, c->self, &name, 1);
    if (h) { ts4_if_atomic_interlocked_dec_881876D0(h); h = 0; }
    o = obj->sub;
    ts4_string_assign_string_88150600(&o->prev, &o->text);
    {
        struct { char *p; char *last; char *end; } t;
        ts4_assign_formatted_text(&t.p, text);
        ts4_string_assign_string_88150600(&o->text, &t.p);
        ts4_destroy_owned_object(t.p);
    }
    {
        char *n = name;
        o->flag29 = (q5s_nmo26_sx_u8)a;
        o->flag2a = (q5s_nmo26_sx_u8)b;
        o->active = 1;
        ts4_str_release(n);
    }
    return 0;
}
