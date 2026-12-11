/* Renderer: BindRenderTarget (renderer-map.md step "Bind the new target", 0x887534F0). Plain route, /Oc:
 * the 0.0f / 1.0f literals need their own lis bases (the LTCG route pools them under one). */
#include "vx1_vector.h"
#include "include/ts4/render.h"

typedef unsigned int u32;

/* D3DSURFACE_DESC as filled by GetLevelDesc; only the size is read here. */
typedef struct Ts4RendSurfaceDesc {
    char pad_0000[0x18];
    u32 width;      /* +0x18 V 887534F0 */
    u32 height;     /* +0x1C V 887534F0 */
} Ts4RendSurfaceDesc;
/* Four zero words passed to the surface creation call (D3DSURFACE_PARAMETERS-like). */
typedef struct Ts4RendSurfaceParams {
    u32 a, b, c, d;
} Ts4RendSurfaceParams;

extern Ts4RendDisplay *lbl_88D45AD4;    /* g_Display */
extern void *lbl_88D49388;              /* shared depth-stencil surface, created on first use */
extern const __vector4 lbl_880FC650;    /* {0, 0, 0, 0}: clear colour */

extern void fn_8828E1B0(Ts4RendDevice *dev, u32 index, void *surface);  /* D3DDevice_SetRenderTarget */
extern void fn_8828E500(Ts4RendDevice *dev, void *surface);             /* D3DDevice_SetDepthStencilSurface */
extern void fn_88289D38(void *texture, u32 level, Ts4RendSurfaceDesc *desc);    /* GetLevelDesc */
extern void *fn_8828AFC0(u32 width, u32 height, u32 format, u32 multisample, Ts4RendSurfaceParams *params);
extern void fn_8828DF30(Ts4RendDevice *dev, Ts4RendViewport *vp);       /* D3DDevice_SetViewport */
extern void fn_8828FA98(Ts4RendDevice *dev, u32 flags, void *rects, void *color, float z);  /* D3DDevice_ClearF */

/* 0x887534F0: unbind colour target 0, bind the shared D24S8 (0x2D200196) depth surface (created at the size
 * of render texture `index` on first use), set a full-size viewport and clear Z (to 1.0) and stencil. */
void ts4_rend_bind_render_target_887534F0(int index)
{
    Ts4RendDisplay *d = lbl_88D45AD4;
    Ts4RendDevice *dev = d->device;
    Ts4RendSurfaceDesc desc;
    float one;
    fn_8828E1B0(dev, 0, 0);
    if (lbl_88D49388 == 0) {
        Ts4RendSurfaceParams params;
        fn_88289D38(d->textures->entries[index].texture, 0, &desc);
        params.a = 0;
        params.c = 0;
        params.b = 0;
        params.d = 0;
        lbl_88D49388 = fn_8828AFC0(desc.width, desc.height, 0x2D200196, 0, &params);
    }
    fn_8828E500(dev, lbl_88D49388);
    fn_88289D38(d->textures->entries[index].texture, 0, &desc);
    {
        Ts4RendViewport vp;
        vp.x = 0;
        vp.y = 0;
        vp.width = desc.width;
        vp.height = desc.height;
        vp.min_z = 0.0f;
        one = 1.0f;
        vp.max_z = one;
        fn_8828DF30(dev, &vp);
    }
    {
        __vector4 color = lbl_880FC650;
        fn_8828FA98(dev, 0x30, 0, &color, one);
    }
}
