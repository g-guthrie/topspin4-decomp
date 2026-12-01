/* Renderer: pass viewport setters and ClearTarget (renderer-map.md "ClearTarget(rt, flags)").
 * LTCG route, /Oc, no pool primer: 0.0 and 1.0 are read through their own symbols so the two constants
 * keep separate lis bases as in the target. */
#include "include/ts4/render.h"

typedef unsigned int u32;
typedef unsigned char u8;

#ifdef _MSC_VER
#define TS4_REND_FI static __forceinline
#else
#define TS4_REND_FI static inline
#endif

extern Ts4RendDisplay *lbl_88D45AD4;            /* g_Display */
extern const float g_ts4_event_value;           /* 0.0f (lbl_8814B440) */
extern const float g_ts4_script_constants[];    /* [0] = 1.0f */

extern void fn_8828DF30(Ts4RendDevice *dev, Ts4RendViewport *vp);   /* D3DDevice_SetViewport */
extern void fn_8828FA98(Ts4RendDevice *dev, u32 flags, void *rects, Ts4RendColorF *color, float z); /* D3DDevice_ClearF */

/* Store the viewport in the pass and in its target (applying the target's copy), then apply it. */
TS4_REND_FI void ts4_rend_pass_apply_viewport(Ts4RendDevice *dev, Ts4RendPassView *self, u32 x, u32 y, u32 w, u32 h)
{
    Ts4RendViewport vp;
    vp.x = x;
    vp.y = y;
    vp.width = w;
    vp.height = h;
    vp.min_z = g_ts4_event_value;
    vp.max_z = g_ts4_script_constants[0];
    self->viewport = vp;
    if ((int)(long)self->target != 0) {
        self->target->viewport = vp;
        fn_8828DF30(lbl_88D45AD4->device, &self->target->viewport);
    }
    fn_8828DF30(dev, &vp);
}

/* 0x8874B668: viewport {x, 0, w, h, 0..1}. */
void ts4_rend_pass_set_viewport_x_8874B668(Ts4RendPassView *self, u32 x, u32 w, u32 h)
{
    Ts4RendDevice *dev = lbl_88D45AD4->device;
    ts4_rend_pass_apply_viewport(dev, self, x, 0, w, h);
}

typedef struct Ts4RendRectF { float x, y, w, h; } Ts4RendRectF;

/* 0x8874B730: use the float rectangle as the viewport, or restore the target's full viewport. */
void ts4_rend_pass_set_viewport_rect_8874B730(Ts4RendPassView *self, Ts4RendRectF *r, u8 use_rect)
{
    Ts4RendDevice *dev = lbl_88D45AD4->device;
    if (use_rect) {
        ts4_rend_pass_apply_viewport(dev, self, (u32)r->x, (u32)r->y, (u32)r->w, (u32)r->h);
    } else if ((int)(long)self->target != 0) {
        self->target->viewport = self->target->full_viewport;
        fn_8828DF30(lbl_88D45AD4->device, &self->target->viewport);
    }
    self->viewport_set = 1;
}

/* By-value colour read: the temporary makes the compiler load all four floats before storing them. */
TS4_REND_FI Ts4RendColorF ts4_rend_texture_clear_color(const Ts4RendTextureEntry *t)
{
    Ts4RendColorF c;
    c.r = t->clear.r;
    c.g = t->clear.g;
    c.b = t->clear.b;
    c.a = t->clear.a;
    return c;
}

/* 0x887533F8 ClearTarget: flags bit0 = colour (D3DCLEAR 0xF), bit1 = Z (0x10), bit2 = stencil (0x20); Z clears
 * to 0.0 on reversed-Z targets, else 1.0; then the target's viewport is applied again. */
void ts4_rend_target_clear_887533F8(Ts4RendTarget *rt, u32 flags)
{
    Ts4RendDisplay *d = lbl_88D45AD4;
    Ts4RendDevice *dev = d->device;
    if (flags) {
        u32 clear = 0;
        if (flags & 1) clear = 0xF;
        if (flags & 4) clear |= 0x20;
        if (flags & 2) clear |= 0x10;
        {
            Ts4RendTextureEntry *t = &d->textures->entries[rt->texture_index];
            Ts4RendColorF color;
            Ts4RendColorF tmp = ts4_rend_texture_clear_color(t);
            color.r = tmp.r;
            color.g = tmp.g;
            color.b = tmp.b;
            color.a = tmp.a;
            fn_8828FA98(dev, clear, 0, &color, rt->reversed_z ? g_ts4_event_value : g_ts4_script_constants[0]);
            fn_8828DF30(dev, &rt->viewport);
        }
    }
}
