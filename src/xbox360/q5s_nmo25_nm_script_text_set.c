/* Script handler (cx35 family): look up a named script object (name given as
 * a C string) and replace the text on its sub-object, keeping the old one.
 * Route: ltcg, /Oc.
 * Levers:
 *  - The string copy / assign / owned-object free callees are
 *    declared __declspec(noalias): the target then keeps the name string in
 *    r29 across them (no reload before the final release). The temporary
 *    text record is 12 bytes, which gives it its own slot at 0x60 and the
 *    0x90 frame. */
#include "fam4_refstr.h"

typedef unsigned int q5s_nmo25_st_u32;
typedef unsigned char q5s_nmo25_st_u8;

#ifdef _MSC_VER
#define Q5S_NMO25_ST_INL static __forceinline
#define Q5S_NMO25_ST_NOALIAS __declspec(noalias)
#else
#define Q5S_NMO25_ST_INL static inline __attribute__((unused))
#define Q5S_NMO25_ST_NOALIAS
#endif

typedef struct Q5sNmo25StVal {
    int type;
    q5s_nmo25_st_u32 reserved;
    union { int integer; double number; } value;
    q5s_nmo25_st_u8 pad[0x28];
} Q5sNmo25StVal;

typedef struct Q5sNmo25StArgs {
    q5s_nmo25_st_u8 reserved[0x380];
    Q5sNmo25StVal *items;
    q5s_nmo25_st_u32 count;
} Q5sNmo25StArgs;

typedef struct Q5sNmo25StCtx {
    q5s_nmo25_st_u8 reserved[4];
    q5s_nmo25_st_u32 self;
    q5s_nmo25_st_u8 reserved2[8];
    Q5sNmo25StArgs *args;
} Q5sNmo25StCtx;

typedef struct Q5sNmo25StSub {
    q5s_nmo25_st_u8 pad[0x28];
    q5s_nmo25_st_u8 b28, b29, b2a;       /* +0x28..0x2A */
    q5s_nmo25_st_u8 pad2b;
    char *text2c;                        /* +0x2C */
    q5s_nmo25_st_u8 pad30[0x44 - 0x30];
    char *text44;                        /* +0x44 */
    int pending;                         /* +0x48 */
    q5s_nmo25_st_u8 pad4c[0x70 - 0x4C];
    q5s_nmo25_st_u32 state;              /* +0x70 */
    q5s_nmo25_st_u8 pad74[0x82 - 0x74];
    q5s_nmo25_st_u8 flag82;              /* +0x82 */
} Q5sNmo25StSub;

typedef struct Q5sNmo25StObj {
    q5s_nmo25_st_u8 pad[0x28];
    Q5sNmo25StSub *sub;                  /* +0x28 */
} Q5sNmo25StObj;

/* 12-byte text record built by ts4_assign_formatted_text, freed through its first word. */
typedef struct Q5sNmo25StText { void *p; int a, b; } Q5sNmo25StText;

extern Q5sNmo25StVal *g_ts4_default_script_value;
extern Q5S_NMO25_ST_NOALIAS void fn_8818EB10(char **out, void *src);
extern Q5sNmo25StObj **fn_881FFA10(void **h, q5s_nmo25_st_u32 self, char **name, q5s_nmo25_st_u32 one);
extern void ts4_if_atomic_interlocked_dec_881876D0(void *h);
extern Q5S_NMO25_ST_NOALIAS void ts4_assign_formatted_text(Q5sNmo25StText *dst, void *src);
extern Q5S_NMO25_ST_NOALIAS void ts4_destroy_owned_object(void *p);
extern void ts4_assign_text_from_c_string(char **dst, const char *src);
extern Q5S_NMO25_ST_NOALIAS void ts4_string_assign_string_88150600(char **dst, void *src);

Q5S_NMO25_ST_INL Q5sNmo25StVal *q5s_nmo25_st_arg_at(Q5sNmo25StArgs *a, q5s_nmo25_st_u32 i)
{
    if (a->count > i) return &a->items[i];
    return g_ts4_default_script_value;
}

/* 0x887A9CC8: obj(arg0 as C string)->sub: text44 = text2c; text2c = arg1; set flags 0x28..0x2A. */
q5s_nmo25_st_u32 ts4_script_obj_set_text_887A9CC8(Q5sNmo25StCtx *c)
{
    char *name; char *key; void *h; Q5sNmo25StSub *o; const char *p0; char **dst;
    p0 = *(const char **)q5s_nmo25_st_arg_at(c->args, 0)->pad;
    fn_8818EB10(&name, q5s_nmo25_st_arg_at(c->args, 1)->pad);
    ts4_assign_text_from_c_string(&key, p0);
    o = (*fn_881FFA10(&h, c->self, &key, 1))->sub;
    if (h) { ts4_if_atomic_interlocked_dec_881876D0(h); h = 0; }
    ts4_str_release(key);
    dst = &o->text2c;
    ts4_string_assign_string_88150600(&o->text44, dst);
    {
        Q5sNmo25StText t;
        ts4_assign_formatted_text(&t, name);
        ts4_string_assign_string_88150600(dst, &t);
        ts4_destroy_owned_object(t.p);
    }
    o->b29 = 1; o->b2a = 1; o->b28 = 1;
    ts4_str_release(name);
    return 0;
}
