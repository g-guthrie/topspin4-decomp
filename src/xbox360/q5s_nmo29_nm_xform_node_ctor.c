/*
 * 0x887B5E20: constructor of a named transform-like node: base ctor ts4_addr_fn_881F7958_881F4108,
 * clears +0x24, vtable lbl_880EF6F0, constructs the pooled string at +0x28, then sets three vec3s at
 * +0x34/+0x40/+0x4c to 0 and the vec3 at +0x58 to 1 (scale). fn_ name kept: d1_leaf_88210000_d.c
 * and fk_003_1.c call fn_887B5E20.
 * Checked: python3 tools/fn_check_ltcg.py src/xbox360/q5s_nmo29_nm_xform_node_ctor.c
 *          fn_887B5E20=0x887B5E20 --flags /Oc --context src/xbox360/pp1_pool_primer.c   -> MATCH (ltcg)
 * Shape: each vec3 is set by an inline helper `set(v, k)` (x, y, z = k); twelve flat stores hoist the
 * 1.0f load above the zero stores (7 off). 0.0f is a named static (g_ts4_event_value reloc accepted).
 */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo29CoStr { u32 w[2]; } Q5sNmo29CoStr;
typedef struct Q5sNmo29CoV3 { float x, y, z; } Q5sNmo29CoV3;
typedef struct Q5sNmo29CoSelf {
    const void *vt;             /* 0x00 */
    u8 pad04[0x24 - 4];
    u32 f24;                    /* 0x24 */
    Q5sNmo29CoStr name;         /* 0x28 */
    u32 pad30;
    Q5sNmo29CoV3 a, b, c, d;    /* 0x34 */
} Q5sNmo29CoSelf;
extern const void *lbl_880EF6F0[];
extern void *ts4_addr_fn_881F7958_881F4108(void *self);
extern void ts4_pool_str8_ctor_8816D1A8(Q5sNmo29CoStr *s);
static const float q5s_nmo29_co_zero = 0.0f;

static void q5s_nmo29_co_v3(Q5sNmo29CoV3 *v, float k)
{
    v->x = k;
    v->y = k;
    v->z = k;
}

Q5sNmo29CoSelf *fn_887B5E20(Q5sNmo29CoSelf *self)
{
    ts4_addr_fn_881F7958_881F4108(self);
    self->f24 = 0;
    self->vt = lbl_880EF6F0;
    ts4_pool_str8_ctor_8816D1A8(&self->name);
    q5s_nmo29_co_v3(&self->a, q5s_nmo29_co_zero);
    q5s_nmo29_co_v3(&self->b, q5s_nmo29_co_zero);
    q5s_nmo29_co_v3(&self->c, q5s_nmo29_co_zero);
    q5s_nmo29_co_v3(&self->d, 1.0f);
    return self;
}
