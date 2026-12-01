/* World subsystem, round 9: hash-keyed service setters (plain route).
 * Same shape as d7y_hash_service_set_888CD6D0.c: forward a handle by key hash, look a typed slot up
 * through the service's vtable slot 10 and store a value. */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sWorldHs_Out { u32 f0, f4, f8; } Q5sWorldHs_Out;
typedef struct Q5sWorldHs_In { void *svc; u32 tag; } Q5sWorldHs_In;
typedef struct Q5sWorldHs_Holder { char pad[0x34]; Q5sWorldHs_Out key; } Q5sWorldHs_Holder;
typedef struct Q5sWorldHs_Obj { void **vt; } Q5sWorldHs_Obj;
typedef void *(*Q5sWorldHs_Slot10)(Q5sWorldHs_Obj *self, Q5sWorldHs_Out *arg, u32 a, u32 b);
extern void ts4_handle_forward_88610778(Q5sWorldHs_Out *out, Q5sWorldHs_Out *in, u32 *key);
extern void *ts4_init_range_and_run_service_opt_88164F60(Q5sWorldHs_Out *out, Q5sWorldHs_In *in, u32 a, u32 count);
extern void *ts4_init_range_and_run_service_opt_88164450(Q5sWorldHs_Out *out, Q5sWorldHs_In *in, u32 a, u32 count);
#define Q5S_WORLD_HS_SLOT10(q, n) \
    ((Q5sWorldHs_Slot10)((Q5sWorldHs_Obj *)(unsigned long)(q)->f0)->vt[10])((Q5sWorldHs_Obj *)(unsigned long)(q)->f0, (q), (q)->f4, (n))

void ts4_world_hash_service_reset_888CD560(Q5sWorldHs_Holder *h)
{
    u32 k1, k2, k3, k4, k5, k6;
    Q5sWorldHs_Out o2;
    Q5sWorldHs_Out o3;
    Q5sWorldHs_Out *p;
    u32 *slot;
    u8 *r;
    {
    Q5sWorldHs_Out o1;
    k1 = 0xFC26CEFFu;
    ts4_handle_forward_88610778(&o1, &h->key, &k1);
    k2 = 0x37F8E895u;
    ts4_init_range_and_run_service_opt_88164F60(&o2, (Q5sWorldHs_In *)&o1, (u32)(unsigned long)&k2, 0);
    slot = (u32 *)Q5S_WORLD_HS_SLOT10(&o2, 4);
    *slot = 0xDD3795ADu;
    k3 = 0xB01F4F95u;
    p = (Q5sWorldHs_Out *)ts4_init_range_and_run_service_opt_88164450(&o3, (Q5sWorldHs_In *)&o1, (u32)(unsigned long)&k3, 0);
    r = (u8 *)Q5S_WORLD_HS_SLOT10(p, 1);
    *r = 0;
    }
    {
    Q5sWorldHs_Out o1b;
    k4 = 0xDCCF9CD0u;
    ts4_handle_forward_88610778(&o1b, &h->key, &k4);
    k5 = 0xF40CCD04u;
    p = (Q5sWorldHs_Out *)ts4_init_range_and_run_service_opt_88164450(&o3, (Q5sWorldHs_In *)&o1b, (u32)(unsigned long)&k5, 0);
    r = (u8 *)Q5S_WORLD_HS_SLOT10(p, 1);
    *r = 0;
    k6 = 0xB01F4F95u;
    p = (Q5sWorldHs_Out *)ts4_init_range_and_run_service_opt_88164450(&o3, (Q5sWorldHs_In *)&o1b, (u32)(unsigned long)&k6, 0);
    r = (u8 *)Q5S_WORLD_HS_SLOT10(p, 1);
    *r = 0;
    }
}

/* 0x888CD7A0: the lookups are inlined here (service vtable +0xB0 find, +0x28 slot). */
typedef struct Q5sWorldHs_Svc Q5sWorldHs_Svc;
typedef struct Q5sWorldHs_SvcVt {
    void *s0[10];
    void *(*slot)(Q5sWorldHs_Svc *self, Q5sWorldHs_Out *arg, u32 a, u32 b);
    void *s2c[33];
    void (*run)(Q5sWorldHs_Svc *self, Q5sWorldHs_Out *in, Q5sWorldHs_Out *out, u32 *key, u32 a, u32 b, u32 c);
} Q5sWorldHs_SvcVt;
struct Q5sWorldHs_Svc { Q5sWorldHs_SvcVt *vt; };
typedef struct Q5sWorldHs_Holder4c { char pad[0x4c]; Q5sWorldHs_Out key; } Q5sWorldHs_Holder4c;

static __inline u8 q5s_world_hs_null(const Q5sWorldHs_Out *h)
{
    return h->f0 == 0 || h->f4 == 0x000FFFFFu;
}

static __inline Q5sWorldHs_Out *q5s_world_hs_find(Q5sWorldHs_Out *out, Q5sWorldHs_Out *in, u32 *key, u32 a, u32 b, u32 c)
{
    out->f0 = 0;
    out->f4 = 0xFFFFF;
    out->f8 = 0;
    if (!q5s_world_hs_null(in)) {
        Q5sWorldHs_Svc *s = (Q5sWorldHs_Svc *)(unsigned long)in->f0;
        s->vt->run(s, in, out, key, a, b, c);
    }
    return out;
}
#define Q5S_WORLD_HS_SLOT(q, n) (((Q5sWorldHs_Svc *)(unsigned long)(q)->f0)->vt->slot((Q5sWorldHs_Svc *)(unsigned long)(q)->f0, (q), (q)->f4, (n)))

void ts4_world_hash_service_fill4_888CD7A0(Q5sWorldHs_Holder4c *h)
{
    int i;
    for (i = 0; i < 4; i++) {
        u32 k1, k2, k3;
        Q5sWorldHs_Out o1, o2, o3;
        Q5sWorldHs_Out *p;
        k1 = 0x982B2212u;
        ts4_handle_forward_88610778(&o1, &h->key, &k1);
        k2 = 0x40FF9EB5u;
        p = q5s_world_hs_find(&o2, &o1, &k2, 2, 4, 4);
        *(int *)Q5S_WORLD_HS_SLOT(p, 4) = i;
        k3 = 0xB01F4F95u;
        p = q5s_world_hs_find(&o3, &o1, &k3, 1, 1, 1);
        *(u8 *)Q5S_WORLD_HS_SLOT(p, 1) = 0;
    }
}
