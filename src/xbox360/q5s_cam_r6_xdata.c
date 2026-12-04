/*
 * cam: build a float3 from a handle's x/y/z children (Swing_DLL.xex 0x888B0148).
 * The node test is written `(u32)h->node == 0` because Ts4RendHandle.node is int (cmpwi otherwise).
 * The three getters are arguments of one inline call; MSVC evaluates them right to left, which gives
 * the target's z, y, x call order.
 */
#include "vx1_vector.h"
#include "include/ts4/render.h"
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct CamF3 { float x, y, z; } CamF3;
typedef struct CamXNode CamXNode;
typedef struct CamXNodeVtbl {
    void *s0[10];
    void *(*alloc)(CamXNode *self, Ts4RendHandle *at, u32 offset, u32 size);              /* +0x28 */
    void *s2c[33];
    void (*find)(CamXNode *self, Ts4RendHandle *in, Ts4RendHandle *out, u32 *type, u32 a, u32 b, u32 c); /* +0xB0 */
} CamXNodeVtbl;
struct CamXNode { CamXNodeVtbl *vt; };

extern Ts4RendHandle *ts4_handle_forward_88150770(Ts4RendHandle *out, Ts4RendHandle *in, u32 *key);
extern float ts4_if_get_u32_off0_8816CCE0(Ts4RendHandle *ref);

static __inline u8 cam_xh_null(const Ts4RendHandle *h) { return (u32)h->node == 0 || h->offset == 0xFFFFFu; }

static __inline CamF3 *cam_f3_init(CamF3 *o, float x, float y, float z)
{
    o->x = x;
    o->y = y;
    o->z = z;
    return o;
}

CamF3 *ts4_cam_xdata_new_f3_888B0148(Ts4RendHandle h)
{
    u32 type = 0x1CC24D6Du;
    Ts4RendHandle at;
    CamF3 *o;
    u32 k_z, k_y, k_x;
    Ts4RendHandle t0, t1, t2;
    at.node = 0;
    at.offset = 0xFFFFFu;
    at.extra = 0;
    if (!cam_xh_null(&h))
        ((CamXNode *)(long)h.node)->vt->find((CamXNode *)(long)h.node, &h, &at, &type, 0x14, 0xc, 4);
    o = (CamF3 *)((CamXNode *)(long)at.node)->vt->alloc((CamXNode *)(long)at.node, &at, at.offset, 0xc);
    k_z = 0x59BC5767u;
    k_y = 0xC0B506DDu;
    k_x = 0xB7B2364Bu;
    return cam_f3_init(o,
        ts4_if_get_u32_off0_8816CCE0(ts4_handle_forward_88150770(&t2, &h, &k_x)),
        ts4_if_get_u32_off0_8816CCE0(ts4_handle_forward_88150770(&t1, &h, &k_y)),
        ts4_if_get_u32_off0_8816CCE0(ts4_handle_forward_88150770(&t0, &h, &k_z)));
}
