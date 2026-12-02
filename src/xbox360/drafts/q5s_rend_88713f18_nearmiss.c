/* nmo4 2026-12-02: still 2 off (addi r31 data vs stfs f1 home of value). Tried LTCG with the callees as context (fam2_handle_forward.c, fk_000.c; plain inlines them, flags(/Ob0)/(/Ob1) stay 2), pointer locals for &value/&key, data assigned after k_group, &self->data inline at both calls: all 2. */
/* nearmiss: 2 off; see blocker in hand-in (param home-store order) */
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

/* Object of 0x88713F18: its data handle at +0x08. */
typedef struct Ts4RendXdataOwner08 {
    char pad_0000[0x8];
    Ts4RendHandle data;     /* +0x08 V 88713F18 */
} Ts4RendXdataOwner08;

/* 0x88713F18: write `value` to float child `key` of the data's group 0xC89E3217, when that child exists. */
void ts4_rend_xdata_set_group_float_88713F18(Ts4RendXdataOwner08 *self, u32 key, float value)
{
    Ts4RendHandle *data = &self->data;
    u32 k_group = 0xc89e3217;
    Ts4RendHandle group;
    Ts4RendHandle found;
    Ts4RendHandle target;
    ts4_handle_forward_88150770(&found, ts4_handle_forward_88610A48(&group, data, &k_group), &key);
    if (!ts4_rend_handle_invalid_u(&found)) {
        ts4_handle_forward_88610A48(&group, data, &k_group);
        ts4_get_u32_off0_8816CD98(ts4_handle_forward_88150770(&target, &group, &key), &value);
    }
}
