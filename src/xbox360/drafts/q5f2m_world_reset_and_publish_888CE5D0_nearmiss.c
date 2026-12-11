/* nearmiss: 121 off by count, about 14 real (the rest is a one-instruction shift); blockers:
 * (1) target keeps len = end - begin in r30 and emits `addi rX,r30,1` for both the child count and
 *     the set_text size; every source form CSEs len + 1 into r30 (tried: named n, int/unsigned mixes,
 *     e + 1 - s forms, nested call through an inline setter, helper adding the 1 inside);
 * (2) the by-value copy of the handle at +0x10 loads f0,f4,f8 into r9,r8,r10 and stores +8,+4,+0
 *     after the key store; struct assignment or field copies give other orders;
 * (3) zero in f0 / 1.0f in f13 and the active byte in r10 (ours: f13/f0, r11).
 * Plain route, flags []. LTCG pools the zero (165 off). Map: fn_888CE5D0 (keep the fn_ name:
 * q5_gameplay_small_h.c calls it). Swing_DLL.xex 0x888CE5D0 (world): when active (+0x34), zero the
 * eight float slots behind +0x1c and set the ninth to 1.0, publish under the 0x9594CECB child of the
 * handle at +0x10: text 0xFE11D138 = the name range (+4..+8), byte 0xA28597C8 = 1, byte 0xB01F4F95 = 0;
 * then set the ten ids behind +0x28 to -1. */
#ifndef _MSC_VER
#define __forceinline inline
#endif
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5f2mRsSvc Q5f2mRsSvc;
typedef struct Q5f2mRsOut { Q5f2mRsSvc *f0; u32 f4, f8; } Q5f2mRsOut;
struct Q5f2mRsSvcVtbl {
    void *s[10];
    void *(*value)(Q5f2mRsSvc *, Q5f2mRsOut *, u32, u32);
    void (*set_text)(Q5f2mRsSvc *, Q5f2mRsOut *, u32, const char *, u32);
    void *s2[32];
    void (*run)(Q5f2mRsSvc *, Q5f2mRsOut *, Q5f2mRsOut *, u32 *, u32, u32, u32);
};
struct Q5f2mRsSvc { struct Q5f2mRsSvcVtbl *vt; };
typedef struct Q5f2mRsSelf {
    void *vt;
    char *name_begin;   /* +0x04 */
    char *name_end;     /* +0x08 */
    u32 pad0c;
    Q5f2mRsOut key;     /* +0x10 */
    float **values;     /* +0x1c: nine float slots */
    char pad20[8];
    short *ids;         /* +0x28: ten ids */
    char pad2c[8];
    u8 active;          /* +0x34 */
} Q5f2mRsSelf;
extern const float g_ts4_script_constants[];
extern Q5f2mRsOut *ts4_handle_forward_88610778(Q5f2mRsOut *out, Q5f2mRsOut *in, u32 *key);
extern Q5f2mRsOut *ts4_init_range_and_run_service_opt_88165D80(Q5f2mRsOut *out, Q5f2mRsOut *in, u32 *key, u32 count);
static __forceinline void q5f2m_rs_set_u8(Q5f2mRsOut *h, const u8 *v) { Q5f2mRsSvc *s = h->f0; *(u8 *)s->vt->value(s, h, h->f4, 1) = *v; }
static __forceinline u8 q5f2m_rs_invalid(const Q5f2mRsOut *h) { if (h->f0 == 0 || h->f4 == 0xFFFFF) return 1; return 0; }
static __forceinline Q5f2mRsOut *q5f2m_rs_child1(Q5f2mRsOut *out, Q5f2mRsOut *in, u32 *key)
{
    out->f0 = 0;
    out->f8 = 0;
    out->f4 = 0xFFFFF;
    if (!q5f2m_rs_invalid(in)) in->f0->vt->run(in->f0, in, out, key, 1, 1, 1);
    return out;
}
void fn_888CE5D0(Q5f2mRsSelf *self)
{
    Q5f2mRsOut cp, h, t, a, b;
    Q5f2mRsOut *p;
    u32 k0, k1, k2, k3;
    u8 on, off;
    char *s;
    char *e;
    float one, zero;
    if (!self->active)
        return;
    zero = 0.0f;
    one = g_ts4_script_constants[0];
    *self->values[0] = zero;
    *self->values[1] = zero;
    *self->values[2] = zero;
    *self->values[3] = zero;
    *self->values[4] = zero;
    *self->values[5] = zero;
    *self->values[6] = zero;
    *self->values[7] = zero;
    *self->values[8] = one;
    k0 = 0x9594CECB;
    cp = self->key;
    ts4_handle_forward_88610778(&h, &cp, &k0);
    k1 = 0xFE11D138;
    s = self->name_begin;
    e = self->name_end;
    p = ts4_init_range_and_run_service_opt_88165D80(&t, &h, &k1, e - s + 1);
    p->f0->vt->set_text(p->f0, p, p->f4, s, e + 1 - s);
    k2 = 0xA28597C8;
    on = 1;
    q5f2m_rs_set_u8(q5f2m_rs_child1(&a, &h, &k2), &on);
    k3 = 0xB01F4F95;
    off = 0;
    q5f2m_rs_set_u8(q5f2m_rs_child1(&b, &h, &k3), &off);
    self->ids[0] = -1;
    self->ids[1] = -1;
    self->ids[2] = -1;
    self->ids[3] = -1;
    self->ids[4] = -1;
    self->ids[5] = -1;
    self->ids[6] = -1;
    self->ids[7] = -1;
    self->ids[8] = -1;
    self->ids[9] = -1;
}
