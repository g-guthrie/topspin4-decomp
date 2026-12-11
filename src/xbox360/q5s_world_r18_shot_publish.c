/* Swing_DLL.xex (world): publish a record under self->key (+0x40) forwarded by hash 0x2322284F: clears flag
 * 0xB01F4F95, writes `value`, 1, the mode string, self->mode and the three floats, then byte `flag`; with
 * `notify` == 1 the set service (0x888C8DC8) runs afterwards. */
typedef unsigned int u32;
typedef unsigned char u8;
typedef unsigned long long u64;
typedef struct Out { u32 f0, f4, f8; } Out;
typedef struct In { void *svc; u32 tag; } In;
typedef struct Q5sWorldSp_Holder { char pad0[0x1c]; u32 mode; char pad1[0x40 - 0x20]; Out key; } Q5sWorldSp_Holder;
typedef struct Ts4Obj { void **vt; } Ts4Obj;
typedef void *(*Ts4Slot10)(Ts4Obj *self, Out *arg, u32 a, u32 b);
typedef void (*Ts4SlotStr)(Ts4Obj *self, Out *arg, u32 a, const char *s, u32 n);
#ifdef _MSC_VER
extern unsigned int strlen(const char *);
#pragma intrinsic(strlen)
#else
#include <string.h>
#endif
extern char lbl_880D3AC4[];
extern char lbl_880D3AE0[];
extern void ts4_handle_forward_88610778(Out *out, Out *in, u32 *key);
extern void *ts4_init_range_and_run_service_opt_88165D80(Out *out, In *in, u32 *key, u32 count);
extern void *ts4_init_range_and_run_service_opt_88164F60(Out *out, In *in, u32 *key, u32 count);
extern void *ts4_init_range_and_run_service_opt_881644F0(Out *out, In *in, u32 *key, u32 count);
extern void *ts4_init_range_and_run_service_opt_88164450(Out *out, In *in, u32 *key, u32 count);
extern void *ts4_init_range_and_run_service_88164ED0(Out *out, In *in, u32 *key);
extern void ts4_hash_service_set_888C8DC8(Q5sWorldSp_Holder *h);
#define TS4_SLOT10(q, n) ((Ts4Slot10)((Ts4Obj *)(unsigned long)(q)->f0)->vt[10])((Ts4Obj *)(unsigned long)(q)->f0, (q), (q)->f4, (n))

/* 0x888D04D8 */
void ts4_world_publish_shot_888D04D8(Q5sWorldSp_Holder *self, u32 value, float x, float y, float z, u8 notify, u8 flag)
{
    u32 k0, k1, k2, k3, k4, k5, k6, k7, k8, k9;
    Out cp, o1, a, b, c, d, e, f, g, h, i;
    Out *p;
    const char *s;
    u32 n;
    k0 = 0x2322284Fu;
    cp = self->key;
    ts4_handle_forward_88610778(&o1, &cp, &k0);
    k1 = 0xB01F4F95u;
    p = (Out *)ts4_init_range_and_run_service_opt_88164450(&a, (In *)&o1, &k1, 0);
    *(u8 *)TS4_SLOT10(p, 1) = 0;
    k2 = 0x634DE3B3u;
    ts4_init_range_and_run_service_opt_881644F0(&b, (In *)&o1, &k2, 0);
    *(u32 *)TS4_SLOT10(&b, 4) = value;
    k3 = 0x7963049Du;
    ts4_init_range_and_run_service_opt_881644F0(&c, (In *)&o1, &k3, 0);
    *(u32 *)TS4_SLOT10(&c, 4) = 1;
    if (self->mode == 0xF5BF4F97u)
        s = lbl_880D3AC4;
    else
        s = lbl_880D3AE0;
    n = (u32)strlen(s) + 1;
    k4 = 0xF59526D0u;
    ts4_init_range_and_run_service_opt_88165D80(&d, (In *)&o1, &k4, n);
    ((Ts4SlotStr)((Ts4Obj *)(unsigned long)d.f0)->vt[11])((Ts4Obj *)(unsigned long)d.f0, &d, d.f4, s, (u32)strlen(s) + 1);
    k5 = 0xC0EB0F74u;
    ts4_init_range_and_run_service_opt_88164F60(&e, (In *)&o1, &k5, 0);
    *(u32 *)TS4_SLOT10(&e, 4) = self->mode;
    k6 = 0xB7B2364Bu;
    ts4_init_range_and_run_service_88164ED0(&f, (In *)&o1, &k6);
    *(float *)TS4_SLOT10(&f, 4) = x;
    k7 = 0xC0B506DDu;
    ts4_init_range_and_run_service_88164ED0(&g, (In *)&o1, &k7);
    *(float *)TS4_SLOT10(&g, 4) = y;
    k8 = 0x59BC5767u;
    ts4_init_range_and_run_service_88164ED0(&h, (In *)&o1, &k8);
    *(float *)TS4_SLOT10(&h, 4) = z;
    k9 = 0x33EC9572u;
    ts4_init_range_and_run_service_opt_88164450(&i, (In *)&o1, &k9, 0);
    *(u8 *)TS4_SLOT10(&i, 1) = flag;
    if (notify == 1)
        ts4_hash_service_set_888C8DC8(self);
}
