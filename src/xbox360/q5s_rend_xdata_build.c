/* Renderer data-handle builders. LTCG route, /Oc. */
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct Ts4RendXdataTarget Ts4RendXdataTarget;
typedef struct Ts4RendXdataRefV { Ts4RendXdataTarget *target; u32 offset, extra; } Ts4RendXdataRefV;
typedef struct Ts4RendXdataTargetVt {
    void *slot_00[10];
    u8 *(*data)(Ts4RendXdataTarget *t, Ts4RendXdataRefV *ref, u32 offset, int size);    /* +0x28 V 886F8450 */
} Ts4RendXdataTargetVt;
struct Ts4RendXdataTarget { Ts4RendXdataTargetVt *vt; };

typedef struct Ts4RendXdataSource {
    char pad_0000[0x1C];
    Ts4RendXdataRefV root;  /* +0x1C V 886F8450 */
} Ts4RendXdataSource;

extern Ts4RendXdataRefV *ts4_handle_forward_88610778(Ts4RendXdataRefV *out, Ts4RendXdataRefV *in, u32 *key);
extern Ts4RendXdataRefV *ts4_init_range_and_run_service_opt_88164450(Ts4RendXdataRefV *out, Ts4RendXdataRefV *in, u32 *key, int count);

/* 0x886F8450: under the source's root handle open child 0xD5E92F0F into *out, create its bool child
 * 0xB809DECD and set it to 1, then touch child 0xCA0C0FC2. Returns out. */
Ts4RendXdataRefV *ts4_rend_xdata_open_enabled_886F8450(Ts4RendXdataRefV *out, Ts4RendXdataSource *src)
{
    Ts4RendXdataRefV root = src->root;
    u32 k1 = 0xd5e92f0f, k2, k3;
    Ts4RendXdataRefV tmp;
    Ts4RendXdataRefV *flag;
    ts4_handle_forward_88610778(out, &root, &k1);
    k2 = 0xb809decd;
    flag = ts4_init_range_and_run_service_opt_88164450(&tmp, out, &k2, 0);
    *flag->target->vt->data(flag->target, flag, flag->offset, 1) = 1;
    k3 = 0xca0c0fc2;
    ts4_handle_forward_88610778(&tmp, out, &k3);
    return out;
}
