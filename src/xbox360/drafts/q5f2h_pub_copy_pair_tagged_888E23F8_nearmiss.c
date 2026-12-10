/* nearmiss: 20 off (no perm run); stack slots of the eight key locals and the 0xb0/0xc0 handle temporaries are permuted, third handle init stores interleave one position off. Slot order invariant to declaration/assignment order, names, pad locals, block scopes (52 off) and inline helper (64 off). */
#ifndef _MSC_VER
#define __forceinline inline
#endif
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct H { void *f0; u32 f4, f8; } H;
typedef struct Rec { char p0[0x10]; float f10, f14, f18; char p1c[0x14]; float f30; } Rec;
typedef struct Arg { u32 w0; } Arg;
typedef struct Self { char p0[0x3c]; H h3c, h48, h54; char p60[0x54]; H hb4, hc0; } Self;
extern const char lbl_880DA690[], lbl_880DA6E8[];
extern void ts4_call_seq_u32_off0_888E2098(Arg *a, u32 b, H *s0, H *s1, H *s2, H *o0, H *o1, H *o2);
extern H *ts4_handle_forward_88610A48(H *out, H *in, u32 *key);
extern void ts4_world_copy_three_and_tag_888D1C70(Self *self, H *src, H *dst, u32 id);
extern int fn_88564F40(char *buf, u32 size, const char *fmt, ...);
extern void ts4_if_set_u32_off0_8862C0E8(H *out, const char *name);
extern Rec *ts4_glue_handle_resolve_88923530(u32 pool, H h, u32 hash);
void f(Self *self, Arg *a, u32 b);
static __forceinline void h_init(H *h) { h->f0 = 0; h->f8 = 0; h->f4 = 0xFFFFF; }
static __forceinline u8 invalid(const H *h) { if (h->f0 == 0 || h->f4 == 0xFFFFF) return 1; return 0; }
void f(Self *self, Arg *a, u32 b)
{
    H o0, o1, o2, t1, t3, t2;
    u32 k6, k7, k3, k4, k1, k2, k5, k8;
    char buf[0x100];
    H *x;
    u32 id;
    h_init(&o0);
    h_init(&o1);
    h_init(&o2);
    ts4_call_seq_u32_off0_888E2098(a, b, &self->h3c, &self->h48, &self->h54, &o0, &o1, &o2);
    id = self->hb4.f4;
    k2 = 0xB894A04C; k1 = 0x725D27D9; k4 = 0xB894A04C; k3 = 0x725D27D9;
    x = ts4_handle_forward_88610A48(&t1, ts4_handle_forward_88610A48(&o2, &self->hb4, &k1), &k2);
    ts4_world_copy_three_and_tag_888D1C70(self, ts4_handle_forward_88610A48(&t3, ts4_handle_forward_88610A48(&t2, &o0, &k3), &k4), x, id);
    id = self->hc0.f4;
    k5 = 0x725D27D9; k7 = 0x725D27D9; k6 = 0xB894A04C; k8 = 0xB894A04C;
    x = ts4_handle_forward_88610A48(&t2, ts4_handle_forward_88610A48(&t3, &self->hc0, &k5), &k6);
    ts4_world_copy_three_and_tag_888D1C70(self, ts4_handle_forward_88610A48(&t1, ts4_handle_forward_88610A48(&o2, &o1, &k7), &k8), x, id);
    fn_88564F40(buf, 0x100, lbl_880DA690, a->w0);
    ts4_if_set_u32_off0_8862C0E8(&t1, buf);
    fn_88564F40(buf, 0x100, lbl_880DA690, lbl_880DA6E8);
    ts4_if_set_u32_off0_8862C0E8(&o2, buf);
    if (!invalid(&o2)) {
        u32 bad = 0;
        if (t1.f0 == 0 || t1.f4 == 0xFFFFF) bad = 1;
        if (!(bad & 0xff)) {
            Rec *s = ts4_glue_handle_resolve_88923530(t1.f8, t1, 0xC8071045);
            Rec *d = ts4_glue_handle_resolve_88923530(o2.f8, o2, 0xC8071045);
            d->f30 = s->f30;
            d->f10 = s->f10;
            d->f10 = s->f14;
            d->f10 = s->f18;
        }
    }
}
