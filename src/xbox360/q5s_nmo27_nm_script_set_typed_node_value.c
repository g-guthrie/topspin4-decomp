/* 0x881D2660: Lua handler (name, value). Copies both arguments into script
 * variants (fn_881C60C8, 0x38 bytes), looks the name up in the context's scene
 * with fn_881FFA10 (handle in h), takes the object's node, or else the first
 * child in its +0x14/+0x18 list, that is of type lbl_88C69578, and when the
 * value variant has type 2 passes its text to ts4_if_get_fn_8819B0C8_8820F068. Drops the handle,
 * destroys both variants (ts4_call_seq_fn_881B19A0_881C6008) and returns 0.
 * Route: ltcg, /Oc.
 * Levers: `char *volatile` lookup temp gives the `mr r11,r10` in the inline
 * release (lever DG); variant size 0x38 sets the 0xf0 frame; the node == 0
 * path jumps straight to the handle drop past its null test: `goto rel` to a
 * label inside the final `if (h) { rel: dec(h); h = 0; }`. */
#ifdef _MSC_VER
#define Q5S_NMO27_SV_INL static __forceinline
#else
#define Q5S_NMO27_SV_INL static inline
#endif
#include "fam4_refstr.h"
typedef unsigned int q5s_nmo27_sv_u32;
typedef unsigned char q5s_nmo27_sv_u8;
typedef struct Q5sNmo27SvVar { int type; q5s_nmo27_sv_u32 r4; q5s_nmo27_sv_u32 r8; q5s_nmo27_sv_u32 rc; char *text; q5s_nmo27_sv_u8 rest[0x24]; } Q5sNmo27SvVar;
typedef struct Q5sNmo27SvVal { q5s_nmo27_sv_u8 raw[0x38]; } Q5sNmo27SvVal;
typedef struct Q5sNmo27SvArgs { q5s_nmo27_sv_u8 reserved[0x380]; Q5sNmo27SvVal *items; q5s_nmo27_sv_u32 count; } Q5sNmo27SvArgs;
typedef struct Q5sNmo27SvCtx { q5s_nmo27_sv_u8 reserved[4]; void *scene; q5s_nmo27_sv_u8 r8[8]; Q5sNmo27SvArgs *args; } Q5sNmo27SvCtx;
typedef struct Q5sNmo27SvNode { q5s_nmo27_sv_u8 pad[0x14]; struct Q5sNmo27SvNode *child; struct Q5sNmo27SvNode *next; } Q5sNmo27SvNode;
typedef struct Q5sNmo27SvObj { q5s_nmo27_sv_u8 pad[0x28]; Q5sNmo27SvNode *node; } Q5sNmo27SvObj;
extern Q5sNmo27SvVal *g_ts4_default_script_value;
extern q5s_nmo27_sv_u8 lbl_88C69578[];
extern void fn_881C60C8(Q5sNmo27SvVar *out, Q5sNmo27SvVal *src);
extern void ts4_call_seq_fn_881B19A0_881C6008(Q5sNmo27SvVar *v);
extern void ts4_assign_text_from_c_string(char *volatile *dst, const char *src);
extern Q5sNmo27SvObj **fn_881FFA10(Q5sNmo27SvObj **h, void *self, char *volatile *name, q5s_nmo27_sv_u32 one);
extern q5s_nmo27_sv_u8 ts4_loop_get_u32_off0_881CB498(Q5sNmo27SvNode *n, void *type);
extern void ts4_if_get_fn_8819B0C8_8820F068(Q5sNmo27SvNode *n, void *v);
extern void ts4_if_atomic_interlocked_dec_881876D0(void *h);

Q5S_NMO27_SV_INL Q5sNmo27SvVal *arg_at(Q5sNmo27SvArgs *a, q5s_nmo27_sv_u32 i)
{
    if (a->count > i) return &a->items[i];
    return g_ts4_default_script_value;
}

q5s_nmo27_sv_u32 ts4_script_set_typed_node_value_881D2660(Q5sNmo27SvCtx *c)
{
    Q5sNmo27SvVar v0, v1;
    Q5sNmo27SvObj *h;
    Q5sNmo27SvNode *n;
    fn_881C60C8(&v0, arg_at(c->args, 0));
    fn_881C60C8(&v1, arg_at(c->args, 1));
    {
        char *volatile t;
        ts4_assign_text_from_c_string(&t, v0.text);
        fn_881FFA10(&h, c->scene, &t, 1);
        ts4_str_release(t);
    }
    if (h) {
        n = h->node;
        if (!n) goto rel;
        if (!ts4_loop_get_u32_off0_881CB498(n, lbl_88C69578)) {
            for (n = h->node->child; n; n = n->next)
                if (ts4_loop_get_u32_off0_881CB498(n, lbl_88C69578)) break;
            if (!n) goto done;
        }
        if (v1.type == 2)
            ts4_if_get_fn_8819B0C8_8820F068(n, &v1.text);
    }
done:
    if (h) {
rel:
        ts4_if_atomic_interlocked_dec_881876D0(h); h = 0;
    }
    ts4_call_seq_fn_881B19A0_881C6008(&v1);
    ts4_call_seq_fn_881B19A0_881C6008(&v0);
    return 0;
}
