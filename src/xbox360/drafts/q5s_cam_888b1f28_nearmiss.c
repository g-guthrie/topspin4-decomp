/* nmo5 2026-12-02: still 4 off (LTCG, auto-context explicit list). Tried pointer to id taken at entry (passed to 8822AFE8), idv read through it, v->x read into a local before idv, idv assigned after k_x / after the first put, a separate compare copy with &idv passed: all 4 (or 20-21). The home stw of id stays first. */
/* nearmiss: 4 off; prologue store order: the `stw r7,0xec(r1)` home store of the address-taken id
 * parameter is scheduled before `mr r31,r3; std r5` here, after `lfs f31,0(r6)` in the target.
 * Without the `idv` copy the id is reloaded from its home for the 0xFFFFF compare (~20 off);
 * passing &idv instead of &id moves it to a new slot (21 off); C++ gives the same code as C.
 * perm_auto (206 candidates) found nothing better.
 * Function 0x888B1F28: write a float3 into a handle's x/y/z children, then (when the c4 handle is set
 * and id != 0xFFFFF) publish id and a byte flag under key 0x4177D348.
 * Check: fn_check_ltcg --flags /Oc --auto-context (pulls fam2_handle_forward.c, fk_003.c,
 * d2a_*_88164ED0.c, d2a_*_opt_88164450.c, clone_byte_with_object_context.c, pp1_pool_primer.c). */
#include "include/ts4/render.h"
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct CamF3 { float x, y, z; } CamF3;
typedef struct CamXNode CamXNode;
typedef struct CamXNodeVtbl {
    void *s0[10];
    void *(*alloc)(CamXNode *self, Ts4RendHandle *at, u32 offset, u32 size); /* +0x28 */
} CamXNodeVtbl;
struct CamXNode { CamXNodeVtbl *vt; };
typedef struct CamXPub { char pad[0xc4]; Ts4RendHandle c4; } CamXPub;

extern Ts4RendHandle *ts4_handle_forward_88150770(Ts4RendHandle *out, Ts4RendHandle *in, u32 *key);
extern Ts4RendHandle *ts4_handle_forward_88610778(Ts4RendHandle *out, Ts4RendHandle *in, u32 *key);
extern Ts4RendHandle *ts4_init_range_and_run_service_8816C8A0(Ts4RendHandle *out, Ts4RendHandle *in, u32 *key);
extern void ts4_get_u32_off0_8822AFE8(Ts4RendHandle *h, u32 *value);
extern Ts4RendHandle *ts4_init_range_and_run_service_opt_88164450(Ts4RendHandle *out, Ts4RendHandle *in, u32 *key, u32 count);
extern void ts4_clone_byte_with_object_context(Ts4RendHandle *h, const u8 *value);
extern const u8 lbl_880CB15E[];

static __inline u8 cam_xh_null(const Ts4RendHandle *h) { return h->node == 0 || h->offset == 0xFFFFFu; }

static __inline void cam_x_put_f(Ts4RendHandle *p, float v)
{
    float *d = (float *)((CamXNode *)(long)p->node)->vt->alloc((CamXNode *)(long)p->node, p, p->offset, 4);
    *d = v;
}

void ts4_cam_xdata_put_f3_888B1F28(CamXPub *self, Ts4RendHandle h, const CamF3 *v, u32 id)
{
    Ts4RendHandle t, c;
    u32 k_x, k_y, k_z, k1, k2, k3;
    u32 idv = id;
    k_x = 0xB7B2364Bu;
    cam_x_put_f(ts4_handle_forward_88150770(&t, &h, &k_x), v->x);
    k_y = 0xC0B506DDu;
    cam_x_put_f(ts4_handle_forward_88150770(&t, &h, &k_y), v->y);
    k_z = 0x59BC5767u;
    cam_x_put_f(ts4_handle_forward_88150770(&t, &h, &k_z), v->z);
    if (!cam_xh_null(&self->c4) && idv != 0xFFFFFu) {
        k1 = 0x4177D348u;
        ts4_handle_forward_88610778(&t, &self->c4, &k1);
        k2 = 0x81180FEDu;
        ts4_get_u32_off0_8822AFE8(ts4_init_range_and_run_service_8816C8A0(&c, &t, &k2), &id);
        k3 = 0xB01F4F95u;
        ts4_clone_byte_with_object_context(ts4_init_range_and_run_service_opt_88164450(&c, &t, &k3, 0), lbl_880CB15E);
    }
}
