/* Renderer objects that own a 12-byte xdata handle: typed reads and writes of its children.
 * LTCG route, /Oc. */
#include "include/ts4/render.h"

typedef unsigned int u32;
typedef unsigned char u8;

extern Ts4RendHandle *ts4_handle_forward_88610A48(Ts4RendHandle *out, Ts4RendHandle *in, u32 *key);
extern Ts4RendHandle *ts4_handle_forward_88150770(Ts4RendHandle *out, Ts4RendHandle *in, u32 *key);
extern int ts4_gp0_xdata_get_int32_88163D18(Ts4RendHandle *ref);
extern u8 ts4_gp0_xdata_get_bool_88163C60(Ts4RendHandle *ref);
extern void ts4_get_u32_off0_8822AFE8(Ts4RendHandle *ref, int *value);          /* int32 write */
extern void ts4_get_u32_off0_8816CD98(Ts4RendHandle *ref, float *value);        /* float write */
extern void ts4_clone_byte_with_object_context(Ts4RendHandle *ref, u8 *value);  /* bool write */

#ifdef _MSC_VER
#define TS4_REND_FI static __forceinline
#else
#define TS4_REND_FI static inline
#endif
TS4_REND_FI u8 ts4_rend_handle_invalid(Ts4RendHandle *r)
{
    return r->node == 0 || r->offset == 0xfffff;
}
TS4_REND_FI u8 ts4_rend_handle_invalid_u(Ts4RendHandle *r)
{
    return (u32)r->node == 0 || r->offset == 0xfffff;
}
TS4_REND_FI int ts4_rend_handle_int_or(Ts4RendHandle *r, int missing)
{
    if (r->offset == 0xfffff) return missing;
    return ts4_gp0_xdata_get_int32_88163D18(r);
}

/* Object of 0x88700E08: an int cached at +0x4C. */
typedef struct Ts4RendXdataIntCache {
    char pad_0000[0x4c];
    int value_4c;           /* +0x4C V 88700E08 */
} Ts4RendXdataIntCache;

/* 0x88700E08: cache the handle's int child 0x6E44407D; -1 when it is missing. */
void ts4_rend_cache_xdata_int_88700E08(Ts4RendXdataIntCache *self, Ts4RendHandle handle)
{
    u32 k_value = 0x6e44407d;
    Ts4RendHandle value;
    ts4_handle_forward_88150770(&value, &handle, &k_value);
    if (!ts4_rend_handle_invalid_u(&value)) {
        self->value_4c = ts4_rend_handle_int_or(&value, -1);
    } else {
        self->value_4c = -1;
    }
}

/* Object of 0x8877D388: its data handle at +0x10. */
typedef struct Ts4RendXdataOwner10 {
    char pad_0000[0x10];
    Ts4RendHandle data;     /* +0x10 V 8877D388 */
} Ts4RendXdataOwner10;

/* 0x8877D388: write int child 0x37F8E895 and bool child 0x016DB2D0 of the object's data; 0 when it has none. */
int ts4_rend_xdata_set_int_and_flag_8877D388(Ts4RendXdataOwner10 *self, int value, u8 flag)
{
    Ts4RendHandle *data = &self->data;
    u32 k_value, k_flag;
    Ts4RendHandle tmp;
    if (ts4_rend_handle_invalid(data)) return 0;
    k_value = 0x37f8e895;
    ts4_get_u32_off0_8822AFE8(ts4_handle_forward_88150770(&tmp, data, &k_value), &value);
    k_flag = 0x016db2d0;
    ts4_clone_byte_with_object_context(ts4_handle_forward_88150770(&tmp, data, &k_flag), &flag);
    return 1;
}
