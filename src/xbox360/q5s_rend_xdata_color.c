/* Renderer xdata colour readers: four float children of a by-value 12-byte handle into {r, g, b, a};
 * a missing component reads 0 (r, g, b) or 1 (a). Plain route, /Oc. */
#include "include/ts4/render.h"

typedef unsigned int u32;

typedef struct Ts4RendColor { float r, g, b, a; } Ts4RendColor;

extern Ts4RendHandle *ts4_handle_forward_88150770(Ts4RendHandle *out, Ts4RendHandle *in, u32 *key);
extern float ts4_if_get_u32_off0_8816CCE0(Ts4RendHandle *ref);

#ifdef _MSC_VER
#define TS4_REND_FI static __forceinline
#else
#define TS4_REND_FI static inline
#endif
TS4_REND_FI float ts4_rend_handle_float(Ts4RendHandle *r, float missing)
{
    if (r->offset == 0xfffff) return missing;
    return ts4_if_get_u32_off0_8816CCE0(r);
}

#define TS4_REND_XDATA_COLOR(NAME) \
    void NAME(Ts4RendColor *out, Ts4RendHandle handle) \
    { \
        u32 k_r = 0xb7b2364b; \
        u32 k_g = 0xc0b506dd; \
        u32 k_b = 0x59bc5767; \
        u32 k_a = 0x270d2bda; \
        Ts4RendHandle tmp; \
        out->r = ts4_rend_handle_float(ts4_handle_forward_88150770(&tmp, &handle, &k_r), 0.0f); \
        out->g = ts4_rend_handle_float(ts4_handle_forward_88150770(&tmp, &handle, &k_g), 0.0f); \
        out->b = ts4_rend_handle_float(ts4_handle_forward_88150770(&tmp, &handle, &k_b), 0.0f); \
        out->a = ts4_rend_handle_float(ts4_handle_forward_88150770(&tmp, &handle, &k_a), 1.0f); \
    }

TS4_REND_XDATA_COLOR(ts4_rend_xdata_color_886F86F8) /* 0x886F86F8 */
TS4_REND_XDATA_COLOR(ts4_rend_xdata_color_886F8830) /* 0x886F8830 */
TS4_REND_XDATA_COLOR(ts4_rend_xdata_color_886F8968) /* 0x886F8968 */

/* Three float children (the r, g, b keys) into {x, y, z}; a missing component reads 0. */
typedef struct Ts4RendVec3 { float x, y, z; } Ts4RendVec3;

#define TS4_REND_XDATA_VEC3(NAME) \
    void NAME(Ts4RendVec3 *out, Ts4RendHandle handle) \
    { \
        u32 k_x = 0xb7b2364b; \
        u32 k_y = 0xc0b506dd; \
        u32 k_z = 0x59bc5767; \
        Ts4RendHandle tmp; \
        out->x = ts4_rend_handle_float(ts4_handle_forward_88150770(&tmp, &handle, &k_x), 0.0f); \
        out->y = ts4_rend_handle_float(ts4_handle_forward_88150770(&tmp, &handle, &k_y), 0.0f); \
        out->z = ts4_rend_handle_float(ts4_handle_forward_88150770(&tmp, &handle, &k_z), 0.0f); \
    }

TS4_REND_XDATA_VEC3(ts4_rend_xdata_vec3_886F8AA0) /* 0x886F8AA0 */
TS4_REND_XDATA_VEC3(ts4_rend_xdata_vec3_8877D628) /* 0x8877D628 */
