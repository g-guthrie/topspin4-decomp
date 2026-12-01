/* Renderer data-handle queries on by-value 12-byte handles ({target, offset, extra}; invalid when target is
 * null or offset == 0xFFFFF). LTCG route, /Oc. */
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct Ts4RendXdataTarget Ts4RendXdataTarget;
typedef struct Ts4RendXdataRefV { Ts4RendXdataTarget *target; u32 offset, extra; } Ts4RendXdataRefV;
typedef struct Ts4RendXdataTargetVt {
    void *slot_00[10];
    Ts4RendXdataRefV *(*data)(Ts4RendXdataTarget *t, Ts4RendXdataRefV *ref, u32 offset, int size);  /* +0x28 V 886F8188 */
    void *slot_2C[9];
    const char *(*string)(Ts4RendXdataTarget *t, Ts4RendXdataRefV *ref, u32 offset, int n);        /* +0x50 V 886F77D8 */
} Ts4RendXdataTargetVt;
struct Ts4RendXdataTarget { Ts4RendXdataTargetVt *vt; };

extern Ts4RendXdataRefV *ts4_handle_forward_88150770(Ts4RendXdataRefV *out, Ts4RendXdataRefV *in, u32 *key);
extern Ts4RendXdataRefV *ts4_init_range_and_run_service_opt_88164450(Ts4RendXdataRefV *out, Ts4RendXdataRefV *in, u32 *key, int count);
extern int ts4_gp0_xdata_get_int32_88163D18(Ts4RendXdataRefV *ref);
extern u8 ts4_gp0_xdata_get_bool_88163C60(Ts4RendXdataRefV *ref);
extern void ts4_get_u32_off0_8822AFE8(Ts4RendXdataRefV *ref, int *value);          /* int32 write */
extern void ts4_clone_byte_with_object_context(Ts4RendXdataRefV *ref, const char *value);
extern const char lbl_880C8FA7[];
extern u32 ts4_crc32_cstr_seed_88608590(u32 seed, const char *s);
extern u32 fn_886ED8E0(u32 name_crc, u32 kind);    /* name hash -> value for a kind (see me_table_kind_for_886F75E0.c) */

#ifdef _MSC_VER
#define TS4_REND_FI static __forceinline
#else
#define TS4_REND_FI static inline
#endif
TS4_REND_FI u8 ts4_rend_xdatav_invalid(Ts4RendXdataRefV *r)
{
    return r->target == 0 || r->offset == 0xfffff;
}
TS4_REND_FI int ts4_rend_xdatav_int(Ts4RendXdataRefV *r)
{
    if (r->offset == 0xfffff) return 0;
    return ts4_gp0_xdata_get_int32_88163D18(r);
}

/* 0x886F8188: follow child 0x0F5F922D to the 12-byte handle it stores, and decrement that handle's int
 * child 0xA242A21E when it is positive (a use count release). */
void ts4_rend_xdata_linked_count_dec_886F8188(Ts4RendXdataRefV handle)
{
    u32 k_link = 0x0f5f922d;
    Ts4RendXdataRefV link;
    ts4_handle_forward_88150770(&link, &handle, &k_link);
    if (!ts4_rend_xdatav_invalid(&link)) {
        Ts4RendXdataRefV linked = *link.target->vt->data(link.target, &link, link.offset, 0xc);
        if (!ts4_rend_xdatav_invalid(&linked)) {
            u32 k_count = 0xa242a21e;
            Ts4RendXdataRefV count;
            ts4_handle_forward_88150770(&count, &linked, &k_count);
            if (!ts4_rend_xdatav_invalid(&count)) {
                int n = ts4_gp0_xdata_get_int32_88163D18(&count);
                if (n > 0) {
                    int next = n - 1;
                    ts4_get_u32_off0_8822AFE8(&count, &next);
                }
            }
        }
    }
}

/* 0x886F82C8: 1 when the handle's bool child 0xB01F4F95 is set or its int child 0xA242A21E is positive.
 * A missing bool child is created first and written from the byte at lbl_880C8FA7. 0 for an invalid handle. */
int ts4_rend_xdata_flag_or_count_886F82C8(Ts4RendXdataRefV handle)
{
    Ts4RendXdataRefV flag;
    u32 k_flag, k_make, k_count;
    int n;
    if (ts4_rend_xdatav_invalid(&handle)) return 0;
    k_flag = 0xb01f4f95;
    ts4_handle_forward_88150770(&flag, &handle, &k_flag);
    if (ts4_rend_xdatav_invalid(&flag)) {
        Ts4RendXdataRefV made;
        k_make = 0xb01f4f95;
        flag = *ts4_init_range_and_run_service_opt_88164450(&made, &handle, &k_make, 0);
        if (!ts4_rend_xdatav_invalid(&flag)) ts4_clone_byte_with_object_context(&flag, lbl_880C8FA7);
    }
    {
        Ts4RendXdataRefV count;
        k_count = 0xa242a21e;
        n = ts4_rend_xdatav_int(ts4_handle_forward_88150770(&count, &handle, &k_count));
    }
    if (ts4_gp0_xdata_get_bool_88163C60(&flag)) return 1;
    return 0 < n;
}

/* 0x886F77D8: value for kind 0/1/2 from a named child of *handle: the child key is 0xDE2ECB76 (kind 0),
 * 0x98539510 (kind 1) or 0xE9CF2CE5 (kind 2), key 0 otherwise; its string is hashed and mapped through
 * fn_886ED8E0. 1 when the child is missing. Handle-based sibling of 0x886F75E0. */
u32 ts4_rend_xdata_kind_value_886F77D8(Ts4RendXdataRefV *handle, u32 kind)
{
    u32 key = 0;
    Ts4RendXdataRefV child;
    u32 res;
    switch (kind) {
    case 0: key = 0xde2ecb76; break;
    case 1: key = 0x98539510; break;
    case 2: key = 0xe9cf2ce5; break;
    }
    res = 1;
    ts4_handle_forward_88150770(&child, handle, &key);
    if (!ts4_rend_xdatav_invalid(&child))
        res = fn_886ED8E0(ts4_crc32_cstr_seed_88608590(0, child.target->vt->string(child.target, &child, child.offset, 1)), kind);
    return res;
}
