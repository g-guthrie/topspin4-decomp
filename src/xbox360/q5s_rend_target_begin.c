/* Renderer: 0x88756638 makes a render target current. It clears the per-frame "resolved" byte, sets the
 * target's colour and depth surfaces on the device, and, when the target is tiled, begins predicated tiling
 * with the clear colour of the target's render-texture entry and the far depth (0.0 for a reversed depth
 * buffer, else 1.0) and then clears everything (flags 0xF); a target without tiles is cleared with the
 * caller's flags. Last it sets the target's viewport.
 * The clear colour goes through a temporary (colour to D3D vector): that is what makes the four loads come
 * before the four stores. Layout names follow drafts/pr1_resolve_rt.c (0x887561A8).
 * LTCG route, /Oc, context pp1_pool_primer.c (1.0f is g_ts4_script_constants[0]; 0.0f is the BINKCONS
 * constant g_ts4_event_value at 0x8814B440). */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Ts4RendTileRect { int x1, y1, x2, y2; } Ts4RendTileRect;
typedef struct Ts4RendColor4 { float r, g, b, a; } Ts4RendColor4;
typedef struct Ts4RendTargetDesc {
    Ts4RendTileRect tile[8];    /* +0x00 V 88756638: tiling rectangles */
    u32 tiles;                  /* +0x80 V 88756638: tile count, 0 = not tiled */
    void *color_surface;        /* +0x84 V 88756638 */
    void *depth_surface;        /* +0x88 V 88756638 */
    int tex_index;              /* +0x8C V 88756638: render-texture table index */
    u32 p90;
    u32 viewport[6];            /* +0x94 V 88756638: D3DVIEWPORT9 */
    u8 pac[0xC4 - 0xAC];
    u8 inverted_depth;          /* +0xC4 V 88756638 */
} Ts4RendTargetDesc;
typedef struct Ts4RendTexEntry {
    u8 p00[0x18];
    Ts4RendColor4 clear;        /* +0x18 V 88756638: clear colour */
    u8 p28[0x1C];               /* entry size 0x44 V 88756638 */
} Ts4RendTexEntry;
typedef struct Ts4RendTexTable { u8 p00[0x24]; Ts4RendTexEntry *ent; /* +0x24 V 88756638 */ } Ts4RendTexTable;
typedef struct Ts4RendFrameFlags { u8 p00[0xA]; u8 resolved; /* +0x0A V 88756638 */ } Ts4RendFrameFlags;
typedef struct Ts4RendDisplay {
    u8 p00[0x10];
    Ts4RendTexTable *tex;       /* +0x10 V 88756638 */
    u8 p14[0xC];
    Ts4RendFrameFlags *frame;   /* +0x20 V 88756638 */
    u8 p24[0x15720 - 0x24];
    void *dev;                  /* +0x15720 V 88756638: D3D device */
} Ts4RendDisplay;

extern Ts4RendDisplay *lbl_88D45AD4;
extern const float g_ts4_event_value;           /* 0.0f */
extern const float g_ts4_script_constants[];    /* [0] = 1.0f */
extern void fn_8828E1B0(void *dev, u32 index, void *surf);      /* D3DDevice_SetRenderTarget */
extern void fn_8828E500(void *dev, void *surf);                 /* D3DDevice_SetDepthStencilSurface */
extern void fn_8829B3F8(void *dev, u32 tiles, const Ts4RendTileRect *rects, const Ts4RendColor4 *clear,
                        float z);                               /* begin predicated tiling */
extern void fn_8828DF30(void *dev, const u32 *viewport);        /* D3DDevice_SetViewport */
extern void ts4_rend_target_clear_887533F8(Ts4RendTargetDesc *rt, u32 flags);

void ts4_rend_target_begin_88756638(Ts4RendTargetDesc *rt, u32 flags)
{
    Ts4RendDisplay *g = lbl_88D45AD4;
    void *dev = g->dev;
    g->frame->resolved = 0;
    fn_8828E1B0(dev, 0, rt->color_surface);
    fn_8828E500(dev, rt->depth_surface);
    if (rt->tiles != 0) {
        const Ts4RendTexEntry *e = &g->tex->ent[rt->tex_index];
        Ts4RendColor4 t, c;
        t.r = e->clear.r;
        t.g = e->clear.g;
        t.b = e->clear.b;
        t.a = e->clear.a;
        c.r = t.r;
        c.g = t.g;
        c.b = t.b;
        c.a = t.a;
        fn_8829B3F8(dev, rt->tiles, rt->tile, &c,
                    rt->inverted_depth ? g_ts4_event_value : g_ts4_script_constants[0]);
        ts4_rend_target_clear_887533F8(rt, 0xF);
    } else {
        ts4_rend_target_clear_887533F8(rt, flags);
    }
    fn_8828DF30(dev, rt->viewport);
}
