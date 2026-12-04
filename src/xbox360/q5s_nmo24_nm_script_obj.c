/* Script handlers that look up a named script object (cx35 family) and
 * test or act on one of its fields, then release the name string.
 * Route: ltcg, /Oc. Lever: `0 != x` (constant on the left) reproduces
 * the `addi r11,r11,0x0` before the subic/subfe bool idiom. */
#include "fam4_refstr.h"

typedef unsigned int q5s_nmo24_so_u32;
typedef unsigned char q5s_nmo24_so_u8;

#ifdef _MSC_VER
#define Q5S_NMO24_SO_INL static __forceinline
#else
#define Q5S_NMO24_SO_INL static inline __attribute__((unused))
#endif

typedef struct Q5sNmo24SoVal {
    int type;
    q5s_nmo24_so_u32 reserved;
    union { int integer; double number; } value;
    q5s_nmo24_so_u8 pad[0x28];
} Q5sNmo24SoVal;

typedef struct Q5sNmo24SoArgs {
    q5s_nmo24_so_u8 reserved[0x380];
    Q5sNmo24SoVal *items;
    q5s_nmo24_so_u32 count;
} Q5sNmo24SoArgs;

typedef struct Q5sNmo24SoCtx {
    q5s_nmo24_so_u8 reserved[4];
    q5s_nmo24_so_u32 self;
    q5s_nmo24_so_u8 reserved2[8];
    Q5sNmo24SoArgs *args;
} Q5sNmo24SoCtx;

typedef struct Q5sNmo24SoSub {
    q5s_nmo24_so_u8 pad[0x48];
    int pending;                         /* +0x48 */
    q5s_nmo24_so_u8 pad4c[0x70 - 0x4C];
    q5s_nmo24_so_u32 state;              /* +0x70 */
    q5s_nmo24_so_u8 pad74[0x82 - 0x74];
    q5s_nmo24_so_u8 flag82;              /* +0x82 */
} Q5sNmo24SoSub;

typedef struct Q5sNmo24SoObj {
    q5s_nmo24_so_u8 pad[0x28];
    Q5sNmo24SoSub *sub;                  /* +0x28 */
} Q5sNmo24SoObj;

extern Q5sNmo24SoVal *g_ts4_default_script_value;
extern void fn_8818EB10(char **out, void *src);
extern Q5sNmo24SoObj **fn_881FFA10(void **h, q5s_nmo24_so_u32 self, char **name, q5s_nmo24_so_u32 one);
extern void ts4_if_atomic_interlocked_dec_881876D0(void *h);
extern void ts4_glue_release_request_88796240(Q5sNmo24SoSub *o);
extern q5s_nmo24_so_u32 lbl_88C6CBF0;

Q5S_NMO24_SO_INL Q5sNmo24SoVal *q5s_nmo24_so_arg_at(Q5sNmo24SoArgs *a, q5s_nmo24_so_u32 i)
{
    if (a->count > i) return &a->items[i];
    return g_ts4_default_script_value;
}

q5s_nmo24_so_u32 ts4_script_obj_get_flag82_887A89C8(Q5sNmo24SoCtx *c)
{
    char *name; void *h; Q5sNmo24SoSub *o; q5s_nmo24_so_u32 r;
    fn_8818EB10(&name, q5s_nmo24_so_arg_at(c->args, 0)->pad);
    o = (*fn_881FFA10(&h, c->self, &name, 1))->sub;
    if (h) { ts4_if_atomic_interlocked_dec_881876D0(h); h = 0; }
    { char *n = name; r = 0 != o->flag82; ts4_str_release(n); }
    return r;
}

q5s_nmo24_so_u32 ts4_script_obj_state_ne_887A8BD8(Q5sNmo24SoCtx *c)
{
    char *name; void *h; Q5sNmo24SoSub *o; q5s_nmo24_so_u32 r;
    fn_8818EB10(&name, q5s_nmo24_so_arg_at(c->args, 0)->pad);
    o = (*fn_881FFA10(&h, c->self, &name, 1))->sub;
    if (h) { ts4_if_atomic_interlocked_dec_881876D0(h); h = 0; }
    { char *n = name; r = o->state != lbl_88C6CBF0; ts4_str_release(n); }
    return r;
}

q5s_nmo24_so_u32 ts4_script_obj_release_request_887A9108(Q5sNmo24SoCtx *c)
{
    char *name; void *h; Q5sNmo24SoSub *o;
    fn_8818EB10(&name, q5s_nmo24_so_arg_at(c->args, 0)->pad);
    o = (*fn_881FFA10(&h, c->self, &name, 1))->sub;
    if (h) { ts4_if_atomic_interlocked_dec_881876D0(h); h = 0; }
    if (o->pending != 0)
        ts4_glue_release_request_88796240(o);
    ts4_str_release(name);
    return 0;
}
