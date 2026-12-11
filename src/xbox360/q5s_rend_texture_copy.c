/* Renderer: 0x88708560 copies the pixel data of one D3D texture into another of the same layout. Under the
 * resource lock of the module at lbl_88D45A4C (+0x154, virtual slots 1/2 = enter/leave) it reads the level-0
 * description of the source, asks the XGraphics header helper (0x882A9780, called with a null texture so
 * that it only computes sizes) for the base and mip data sizes of width x height x levels in that format,
 * and copies the base data (+0x20, address in the upper 20 bits) and the mip data (+0x30) with memcpy.
 * The level count is the 4-bit field at bit 6 of +0x2C plus one. Returns 1, or 0 when there is no
 * destination. LTCG route, /Oc, no context. */
typedef unsigned int u32;
typedef unsigned char u8;

/* D3DSURFACE_DESC as filled by 0x88289D38 (same layout as drafts/pr1_resolve_rt.c). */
typedef struct Ts4RendSurfDesc {
    u32 format;     /* +0x00 V 88708560 */
    u32 type, usage, pool, multisample, multisample_quality;
    u32 width;      /* +0x18 V 88708560 */
    u32 height;     /* +0x1C V 88708560 */
} Ts4RendSurfDesc;
/* The part of the D3D texture header this function reads. */
typedef struct Ts4RendD3DTexture {
    u8 p00[0x20];
    u32 base;       /* +0x20 V 88708560: base data address in the upper 20 bits */
    u8 p24[8];
    u32 size_bits;  /* +0x2C V 88708560: bits 6..9 = last mip level */
    u32 mip;        /* +0x30 V 88708560: mip data address in the upper 20 bits */
} Ts4RendD3DTexture;
typedef struct Ts4RendLock Ts4RendLock;
typedef struct Ts4RendLockVt {
    void *slot0;
    void (*enter)(Ts4RendLock *l);      /* +0x04 V 88708560 */
    void (*leave)(Ts4RendLock *l);      /* +0x08 V 88708560 */
} Ts4RendLockVt;
struct Ts4RendLock { Ts4RendLockVt *vt; };
typedef struct Ts4RendResourceModule {
    u8 p000[0x154];
    Ts4RendLock lock;                   /* +0x154 V 88708560 */
} Ts4RendResourceModule;

extern Ts4RendResourceModule *lbl_88D45A4C;
extern void fn_88289D38(Ts4RendD3DTexture *tex, u32 level, Ts4RendSurfDesc *desc);     /* D3DTexture_GetLevelDesc */
extern u32 fn_882A9780(u32 width, u32 height, u32 levels, u32 usage, u32 format, u32 pool, u32 base_offset,
                       u32 mip_offset, u32 pitch, void *texture, u32 *base_size, u32 *mip_size);
#ifdef _MSC_VER
extern void *memcpy(void *dst, const void *src, u32 n);
#else
#include <string.h>
#endif

/* Data address of a texture header word: the upper 20 bits (the cast through unsigned long only keeps
 * 64-bit hosts quiet). */
#define TS4_REND_TEX_DATA(word) ((void *)(unsigned long)((word) & ~0xFFFu))

int ts4_rend_texture_copy_data_88708560(Ts4RendD3DTexture *src, Ts4RendD3DTexture *dst)
{
    if (dst) {
        Ts4RendResourceModule *m = lbl_88D45A4C;
        Ts4RendSurfDesc desc;
        u32 base_size, mip_size;
        m->lock.vt->enter(&m->lock);
        fn_88289D38(src, 0, &desc);
        base_size = 0;
        mip_size = 0;
        fn_882A9780(desc.width, desc.height, ((src->size_bits >> 6) & 0xF) + 1, 0, desc.format, 1, 0, 0, 0, 0,
                    &base_size, &mip_size);
        memcpy(TS4_REND_TEX_DATA(dst->base), TS4_REND_TEX_DATA(src->base), base_size);
        memcpy(TS4_REND_TEX_DATA(dst->mip), TS4_REND_TEX_DATA(src->mip), mip_size);
        m->lock.vt->leave(&m->lock);
        return 1;
    }
    return 0;
}
