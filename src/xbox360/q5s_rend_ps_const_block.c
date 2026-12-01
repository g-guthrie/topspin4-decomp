/* Renderer: upload one block of the display's constant bank to pixel shader registers c29-c31 (the inlined
 * D3D SetPixelShaderConstantF: four float stores per register and the pending-mask bit). Called by the
 * render packet loop when a packet's constant block changes (renderer-map.md 4.2). LTCG route, /Oc. */
#include "include/ts4/render.h"

typedef unsigned int u32;

extern Ts4RendDisplay *lbl_88D45AD4;    /* g_Display */

#ifdef _MSC_VER
#define TS4_REND_FI static __forceinline
#else
#define TS4_REND_FI static inline
#endif

/* Inlined D3DDevice_SetPixelShaderConstantF for one register. The destination is a float pointer local: with
 * direct member stores the compiler forwards the pending mask between registers. */
TS4_REND_FI void ts4_rend_device_set_ps_const(Ts4RendDevice *d, u32 reg, const float *p)
{
    float *dst = &d->ps_const[reg].x;
    dst[0] = p[0];
    dst[1] = p[1];
    dst[2] = p[2];
    dst[3] = p[3];
    d->pending_ps |= 0x8000000000000000ULL >> (reg / 4);
}

/* 0x887074E0: rows 0-2 of constant block `block` -> pixel shader c29, c30, c31. */
void ts4_rend_set_ps_const_block_887074E0(int block)
{
    Ts4RendDisplay *g = lbl_88D45AD4;
    Ts4RendConstBlock *b = g->const_blocks + block;
    Ts4RendDevice *d = g->device;
    ts4_rend_device_set_ps_const(d, 29, &b->row[0].x);
    ts4_rend_device_set_ps_const(d, 30, &b->row[1].x);
    ts4_rend_device_set_ps_const(d, 31, &b->row[2].x);
}
