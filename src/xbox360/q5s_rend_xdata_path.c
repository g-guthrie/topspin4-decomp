/* Renderer xdata path getters: follow child 0x48866636 of a by-value 12-byte handle, then a typed child of
 * that, and read it; a default when either step is unresolved. LTCG route, /Oc. */
#include "include/ts4/render.h"

typedef unsigned int u32;
typedef unsigned char u8;

extern Ts4RendHandle *ts4_handle_forward_88610A48(Ts4RendHandle *out, Ts4RendHandle *in, u32 *key);
extern Ts4RendHandle *ts4_handle_forward_88150770(Ts4RendHandle *out, Ts4RendHandle *in, u32 *key);
extern u8 ts4_reader_read_u8_88177AC0(Ts4RendHandle *ref);
extern float ts4_if_get_u32_off0_8816CCE0(Ts4RendHandle *ref);
extern float g_ts4_event_value;
extern u8 ts4_gp0_xdata_get_bool_88163C60(Ts4RendHandle *ref);
extern int ts4_gp0_xdata_get_int32_88163D18(Ts4RendHandle *ref);

#ifdef _MSC_VER
#define TS4_REND_FI static __forceinline
#else
#define TS4_REND_FI static inline
#endif
TS4_REND_FI u8 ts4_rend_handle_invalid(Ts4RendHandle *r)
{
    return (u32)r->node == 0 || r->offset == 0xfffff;
}

TS4_REND_FI int ts4_rend_handle_int(Ts4RendHandle *r)
{
    if (r->offset == 0xfffff) return 0;
    return ts4_gp0_xdata_get_int32_88163D18(r);
}

/* Same path, int leaf. */
#define TS4_REND_XDATA_PATH_INT_GETTER(NAME, HASH) \
    int NAME(Ts4RendHandle handle) \
    { \
        u32 k_group = 0x48866636; \
        u32 k_value = HASH; \
        Ts4RendHandle group; \
        Ts4RendHandle value; \
        int result; \
        ts4_handle_forward_88610A48(&group, &handle, &k_group); \
        result = 0; \
        if (!ts4_rend_handle_invalid(&group)) { \
            ts4_handle_forward_88150770(&value, &group, &k_value); \
            if (!ts4_rend_handle_invalid(&value)) result = ts4_rend_handle_int(&value); \
        } \
        return result; \
    }

#define TS4_REND_XDATA_PATH_GETTER(TYPE, NAME, HASH, READ, DEFAULT) \
    TYPE NAME(Ts4RendHandle handle) \
    { \
        u32 k_group = 0x48866636; \
        u32 k_value = HASH; \
        Ts4RendHandle group; \
        Ts4RendHandle value; \
        ts4_handle_forward_88610A48(&group, &handle, &k_group); \
        if (!ts4_rend_handle_invalid(&group)) { \
            ts4_handle_forward_88150770(&value, &group, &k_value); \
            if (!ts4_rend_handle_invalid(&value)) { \
                if (value.offset != 0xfffff) return READ(&value); \
            } \
        } \
        return DEFAULT; \
    }

TS4_REND_XDATA_PATH_GETTER(u8, ts4_rend_xdata_path_u8_886FF0B0, 0x798d4e0a, ts4_reader_read_u8_88177AC0, 0) /* 0x886FF0B0 */
TS4_REND_XDATA_PATH_GETTER(u8, ts4_rend_xdata_path_u8_886FF1A0, 0xb74b7758, ts4_reader_read_u8_88177AC0, 1) /* 0x886FF1A0 */
TS4_REND_XDATA_PATH_GETTER(float, ts4_rend_xdata_path_float_886FF290, 0x1e362766, ts4_if_get_u32_off0_8816CCE0, g_ts4_event_value) /* 0x886FF290 */
TS4_REND_XDATA_PATH_INT_GETTER(ts4_rend_xdata_path_int_886FF380, 0x1f2d511c) /* 0x886FF380 */
TS4_REND_XDATA_PATH_INT_GETTER(ts4_rend_xdata_path_int_886FF470, 0x50b28309) /* 0x886FF470 */
TS4_REND_XDATA_PATH_GETTER(u8, ts4_rend_xdata_path_bool_886FE230, 0xfdb5ea5d, ts4_gp0_xdata_get_bool_88163C60, 0) /* 0x886FE230 */

extern Ts4RendDisplay *lbl_88D45AD4;    /* g_Display */

/* 0x88700000: add the int at child 0x1F2D511C / 0x9BD0BE71 of the handle to the display's running total
 * (+0x15630); nothing when the first child is missing. */
void ts4_rend_display_add_xdata_total_88700000(Ts4RendHandle handle)
{
    u32 k_group = 0x1f2d511c;
    u32 k_value = 0x9bd0be71;
    Ts4RendHandle group;
    Ts4RendHandle value;
    ts4_handle_forward_88610A48(&group, &handle, &k_group);
    if (!ts4_rend_handle_invalid(&group)) {
        Ts4RendDisplay *display = lbl_88D45AD4;
        display->xdata_total_15630 += ts4_rend_handle_int(ts4_handle_forward_88150770(&value, &group, &k_value));
    }
}

/* 0x88703AC0: 1 when the handle is valid and its int child 0x64A3FDE0 is non-zero. */
int ts4_rend_xdata_int_child_nonzero_88703AC0(Ts4RendHandle handle)
{
    if (!ts4_rend_handle_invalid(&handle)) {
        u32 k_value = 0x64a3fde0;
        Ts4RendHandle value;
        ts4_handle_forward_88150770(&value, &handle, &k_value);
        return 0 != ts4_rend_handle_int(&value);
    }
    return 0;
}
