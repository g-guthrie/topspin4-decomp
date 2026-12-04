/* nearmiss: register-only (41 lines shifted by the extra saved register): the target keeps &prm, the 10th
 * Resolve argument, in callee-saved r29 (__savegprlr_29); every form tried (direct, pointer local, inline
 * init/return helpers, by-value maker, forceinline Resolve wrapper, C++) keeps it in volatile r5. LTCG /Oc, no context.
 * 0x88756720: resolve the depth buffer into render texture `index` (D3DDevice_Resolve flags 4, ColorFormat
 * D3DFMT_UNKNOWN, DepthFormat = the texture format, ClearZ 1.0). */
#include "vx1_vector.h"
#include "include/ts4/render.h"
typedef unsigned int u32;
typedef struct Ts4RendSurfaceDesc { u32 format; u32 type; u32 usage; u32 pool; u32 ms; u32 msq; u32 width; u32 height; } Ts4RendSurfaceDesc;
typedef struct Ts4RendResolveParams { u32 color_format; u32 zero; u32 depth_format; } Ts4RendResolveParams;
extern Ts4RendDisplay *lbl_88D45AD4;
extern const __vector4 lbl_880FC650;
extern const float g_ts4_script_constants[];
extern void fn_88289D38(void *tex, u32 level, Ts4RendSurfaceDesc *desc);
extern void fn_88294450(Ts4RendDevice *dev, u32 flags, const void *rect, void *dest, const void *pt, u32 a6,
                        const __vector4 *color, float z, u32 stencil, const Ts4RendResolveParams *params);
void ts4_rend_resolve_depth_to_texture_88756720(int index)
{
    Ts4RendDisplay *d = lbl_88D45AD4;
    Ts4RendDevice *dev = d->device;
    void *tex = d->textures->entries[index].texture;
    Ts4RendSurfaceDesc desc;
    Ts4RendResolveParams prm;
    __vector4 color;
    fn_88289D38(tex, 0, &desc);
    prm.zero = 0;
    prm.color_format = (u32)-1;
    color = lbl_880FC650;
    prm.depth_format = desc.format;
    fn_88294450(dev, 4, 0, tex, 0, 0, &color, g_ts4_script_constants[0], 0, &prm);
}
