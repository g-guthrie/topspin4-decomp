/* Swing_DLL.xex 0x888B1230: constructor of a camera object derived from the ball-trail emitter base
 * (ts4_ball_emitter_ctor_888AF5C0, 0x80 bytes; vtable lbl_880DC6F0). Three handles {0, 0xFFFFF, 0} at
 * +0x80/+0x8C/+0x98 are constructed and then reset again, the words +0xA4..+0xAC, the byte +0xB0 and the
 * word +0xB4 are cleared, and the four words at +0xB8 are zeroed.
 * Route: LTCG /Oc (the callee keeps `self` in r3).
 * Codegen note: the second pass over the handles is a separate inline with the id store first (the three
 * dead `addi r10,r3,off`); the dead `addi r11,r3,0xb8` needs the zero fill written as a counted loop over
 * the sub-struct, a run of four stores or a helper taking `u32 *` leaves none. */
#ifndef _MSC_VER
#define __forceinline inline
#endif
typedef unsigned int u32;
typedef struct Q5f2gCamHandle { u32 obj, id, extra; } Q5f2gCamHandle;
typedef struct Q5f2gCamQuad { u32 w[4]; } Q5f2gCamQuad;
typedef struct Q5f2gCamHandles {
    const void *vt;
    char base[0x7c];
    Q5f2gCamHandle h0, h1, h2; /* +0x80 */
    u32 fa4, fa8, fac;
    unsigned char fb0;
    u32 fb4;
    Q5f2gCamQuad q;            /* +0xB8 */
} Q5f2gCamHandles;
extern Q5f2gCamHandles *ts4_ball_emitter_ctor_888AF5C0(Q5f2gCamHandles *self);
extern const char lbl_880DC6F0[];

Q5f2gCamHandles *ts4_cam_handles_emitter_ctor_888B1230(Q5f2gCamHandles *o);

static __forceinline void q5f2g_cam_handle_init(Q5f2gCamHandle *t)
{
    t->obj = 0;
    t->id = 0xFFFFF;
    t->extra = 0;
}

static __forceinline void q5f2g_cam_handle_reset(Q5f2gCamHandle *t)
{
    t->id = 0xFFFFF;
    t->obj = 0;
    t->extra = 0;
}

static __forceinline void q5f2g_cam_quad_init(Q5f2gCamQuad *q)
{
    int i;
    for (i = 0; i < 4; i++)
        q->w[i] = 0;
}

Q5f2gCamHandles *ts4_cam_handles_emitter_ctor_888B1230(Q5f2gCamHandles *o)
{
    ts4_ball_emitter_ctor_888AF5C0(o);
    o->vt = lbl_880DC6F0;
    q5f2g_cam_handle_init(&o->h0);
    q5f2g_cam_handle_init(&o->h1);
    q5f2g_cam_handle_init(&o->h2);
    o->fa4 = 0;
    o->fa8 = 0;
    o->fac = 0;
    o->fb0 = 0;
    o->fb4 = 0;
    q5f2g_cam_handle_reset(&o->h0);
    q5f2g_cam_handle_reset(&o->h1);
    q5f2g_cam_handle_reset(&o->h2);
    q5f2g_cam_quad_init(&o->q);
    return o;
}
