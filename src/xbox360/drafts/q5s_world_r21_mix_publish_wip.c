/* World subsystem, round 21 (LTCG route, /Oc).
 * Swing_DLL.xex 0x888CE0B0: slot 1 of vtable 0x880DBEB8 (object laid out by ts4_init_table_obj_888DF4E0).
 * When enabled (+0x34), reads ten inputs through the u16 index vector at +0x28 (0xFFFF = unused, 0.0f), mixes
 * them into nine outputs written through the float-pointer vector at +0x1C, then publishes through the data
 * handle at +0x10: forwards by hash 0x9594CECB, writes the name string (+0x04..+0x08) to field 0xFE11D138,
 * sets bool 0xA28597C8 and clears bool 0xB01F4F95. */
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef struct Out { u32 f0, f4, f8; } Out;
typedef struct In { void *svc; u32 tag; } In;
typedef struct Ts4Obj { void **vt; } Ts4Obj;
typedef void *(*Ts4Slot10)(Ts4Obj *self, Out *arg, u32 a, u32 b);
typedef void (*Ts4SlotStr)(Ts4Obj *self, Out *arg, u32 a, const char *s, u32 n);

typedef struct Q5sWorldMix_Obj {
    void *vt;            /* +0x00 */
    char *name_begin;    /* +0x04 */
    char *name_end;      /* +0x08 */
    char *name_cap;      /* +0x0C */
    Out handle;          /* +0x10 */
    float **outs;        /* +0x1C vector<float *> (9) */
    float **outs_end;
    float **outs_cap;
    u16 *index;          /* +0x28 vector<u16> (10) */
    u16 *index_end;
    u16 *index_cap;
    u8 enabled;          /* +0x34 */
} Q5sWorldMix_Obj;

extern Out *ts4_handle_forward_88610778(Out *out, Out *src, u32 *key);
extern void *ts4_init_range_and_run_service_opt_88165D80(Out *out, In *in, u32 *key, u32 count);
#define TS4_SLOT10(q, n) ((Ts4Slot10)((Ts4Obj *)(unsigned long)(q)->f0)->vt[10])((Ts4Obj *)(unsigned long)(q)->f0, (q), (q)->f4, (n))

/* The 1-byte-field form of ts4_init_range_and_run_service_opt_88164450 (count 0 -> 1), written in place. */
static Out *q5s_mix_field1(Out *out, In *in, u32 *key)
{
    u32 bad = 0;
    void **svc;
    out->f0 = 0;
    out->f8 = 0;
    out->f4 = 0xFFFFF;
    svc = (void **)in->svc;
    if (!svc || in->tag == 0xFFFFF)
        bad = 1;
    if (!(bad & 0xff))
        ((void (*)(void *, In *, Out *, u32 *, u32, u32, u32))((void **)*svc)[44])(svc, in, out, key, 1, 1, 1);
    return out;
}

static float q5s_mix_at(const float *vals, short i)
{
    return vals[i];
}

static float q5s_mix_in(const float *vals, u16 idx)
{
    float r;
    if (idx != 0xFFFF)
        r = q5s_mix_at(vals, idx);
    else
        r = 0.0f;
    return r;
}

static float q5s_mix_over(float x)
{
    if (x >= 0.5f)
        return (x - 0.5f) * 2.0f;
    return 0.0f;
}

/* 0x888CE0B0 */
void ts4_world_mix_publish_888CE0B0(Q5sWorldMix_Obj *self, u32 unused, const float *vals)
{
    float v0, v1, v2, v3, v4, v5, v6, v7, v8, v9;
    float s, t;
    u16 *ix;
    u32 k0, k1, k2, k3;
    Out h, f, a, b, c;
    Out *p;
    u32 n;
    char *name;
    (void)unused;
    if (!self->enabled)
        return;
    ix = self->index;
    {
        int i;
        float in[10];
        for (i = 0; i < 10; i++)
            in[i] = q5s_mix_in(vals, ix[i]);
        v0 = in[0]; v1 = in[1]; v2 = in[2]; v3 = in[3]; v4 = in[4];
        v5 = in[5]; v6 = in[6]; v7 = in[7]; v8 = in[8]; v9 = in[9];
    }
#if 0
    v0 = q5s_mix_in(vals, ix[0]);
    v1 = q5s_mix_in(vals, ix[1]);
    v2 = q5s_mix_in(vals, ix[2]);
    v3 = q5s_mix_in(vals, ix[3]);
    v4 = q5s_mix_in(vals, ix[4]);
    v5 = q5s_mix_in(vals, ix[5]);
    v6 = q5s_mix_in(vals, ix[6]);
    v7 = q5s_mix_in(vals, ix[7]);
    v8 = q5s_mix_in(vals, ix[8]);
    v9 = q5s_mix_in(vals, ix[9]);
#endif
    if (v8 + v7 > 0.6f)
        s = v7 * 0.5555556f + v8 * 0.71428573f;
    else
        s = v8 * 0.45454544f + v7 * 0.2857143f;
    t = 0.0f;
    if (v1 >= 0.5f)
        t = ((v1 - 0.5f) * 0.6666667f + q5s_mix_over(v2)) * 0.5f;
    *self->outs[0] = s - v6;
    *self->outs[1] = s - v6;
    *self->outs[2] = ((v5 + v4) + v8) * 0.5f + v7 - (q5s_mix_over(v6) + v3);
    *self->outs[3] = t - q5s_mix_over(v3);
    *self->outs[4] = v3 - ((v0 + v1) * 0.5f + v2 * 0.6666667f);
    *self->outs[5] = v3 - ((v0 + v1) * 0.5f + v2 * 0.6666667f);
    *self->outs[6] = (v8 * 0.33333334f + v7 * 0.5f) - (v9 * 1.6666666f + v6 * 0.33333334f);
    *self->outs[7] = (v8 * 0.33333334f + v7 * 0.5f) - (v9 * 1.6666666f + v6 * 0.33333334f);
    *self->outs[8] = 1.5f;
    k0 = 0x9594CECBu;
    h = self->handle;
    ts4_handle_forward_88610778(&f, &h, &k0);
    k1 = 0xFE11D138u;
    name = self->name_begin;
    n = (u32)(self->name_end - name);
    p = (Out *)ts4_init_range_and_run_service_opt_88165D80(&a, (In *)&f, &k1, n + 1);
    ((Ts4SlotStr)((Ts4Obj *)(unsigned long)p->f0)->vt[11])((Ts4Obj *)(unsigned long)p->f0, p, p->f4, name, n + 1);
    k2 = 0xA28597C8u;
    p = (Out *)q5s_mix_field1(&b, (In *)&f, &k2);
    *(u8 *)TS4_SLOT10(p, 1) = 1;
    k3 = 0xB01F4F95u;
    p = (Out *)q5s_mix_field1(&c, (In *)&f, &k3);
    *(u8 *)TS4_SLOT10(p, 1) = 0;
}
