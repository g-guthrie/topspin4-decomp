/* Renderer data-handle readers with a caller default. Handles are 12-byte {node, offset, extra};
 * invalid when node == 0 or offset == 0xFFFFF. LTCG route, /Oc. */
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct Ts4RendXdataRef { u32 node, offset, extra; } Ts4RendXdataRef;

extern Ts4RendXdataRef *ts4_handle_forward_88150770(Ts4RendXdataRef *out, Ts4RendXdataRef *in, u32 *key);
extern float ts4_if_get_u32_off0_8816CCE0(Ts4RendXdataRef *ref);    /* float read */
extern const float g_ts4_event_value;                                  /* 0.0f */

#ifdef _MSC_VER
#define TS4_REND_FI static __forceinline
#else
#define TS4_REND_FI static inline
#endif
TS4_REND_FI u8 ts4_rend_xdata_invalid(Ts4RendXdataRef *r)
{
    return r->node == 0 || r->offset == 0xfffff;
}
TS4_REND_FI float ts4_rend_xdata_float(Ts4RendXdataRef *r)
{
    if (r->offset == 0xfffff) return g_ts4_event_value;
    return ts4_if_get_u32_off0_8816CCE0(r);
}

/* 0x886F7E68: float value of the child `*key` of a by-value handle; `*fallback` when the handle or the
 * child is invalid. */
float ts4_rend_xdata_child_float_or_886F7E68(Ts4RendXdataRef handle, u32 *key, float *fallback)
{
    float d = *fallback;
    if (!ts4_rend_xdata_invalid(&handle)) {
        Ts4RendXdataRef child;
        ts4_handle_forward_88150770(&child, &handle, key);
        if (!ts4_rend_xdata_invalid(&child)) return ts4_rend_xdata_float(&child);
    }
    return d;
}

extern u8 ts4_gp0_xdata_get_bool_88163C60(Ts4RendXdataRef *ref);
TS4_REND_FI u8 ts4_rend_xdata_bool(Ts4RendXdataRef *r)
{
    if (r->offset == 0xfffff) return 0;
    return ts4_gp0_xdata_get_bool_88163C60(r);
}

/* 0x886F7CD8: bool value of the child `*key` of a by-value handle; `*fallback` when the handle or the
 * child is invalid. */
u8 ts4_rend_xdata_child_bool_or_886F7CD8(Ts4RendXdataRef handle, u32 *key, u8 *fallback)
{
    u8 d = *fallback;
    if (!ts4_rend_xdata_invalid(&handle)) {
        Ts4RendXdataRef child;
        ts4_handle_forward_88150770(&child, &handle, key);
        if (!ts4_rend_xdata_invalid(&child)) return ts4_rend_xdata_bool(&child);
    }
    return d;
}

typedef struct Ts4RendVec4 { float x, y, z, w; } Ts4RendVec4;
TS4_REND_FI float ts4_rend_xdata_float_or(Ts4RendXdataRef *r, float fallback)
{
    if (r->offset == 0xfffff) return fallback;
    return ts4_if_get_u32_off0_8816CCE0(r);
}

/* 0x886F85B0: read four float children of a by-value handle into a 4-float vector:
 * x = 0xB7B2364B, y = 0xC0B506DD, z = 0x59BC5767, w = 0x270D2BDA (read w first); 0.0 for a missing child.
 * The zero is one local copy taken after the first child lookup; each lookup has its own temporary. */
void ts4_rend_xdata_read_vec4_886F85B0(Ts4RendVec4 *out, Ts4RendXdataRef handle)
{
    u32 kx = 0xb7b2364b, ky = 0xc0b506dd, kz = 0x59bc5767, kw = 0x270d2bda;
    Ts4RendXdataRef tw, tz, ty, tx;
    Ts4RendXdataRef *rw = ts4_handle_forward_88150770(&tw, &handle, &kw);
    float zero = g_ts4_event_value;
    float w = ts4_rend_xdata_float_or(rw, zero);
    float z = ts4_rend_xdata_float_or(ts4_handle_forward_88150770(&tz, &handle, &kz), zero);
    float y = ts4_rend_xdata_float_or(ts4_handle_forward_88150770(&ty, &handle, &ky), zero);
    float x = ts4_rend_xdata_float_or(ts4_handle_forward_88150770(&tx, &handle, &kx), zero);
    out->x = x;
    out->y = y;
    out->z = z;
    out->w = w;
}
