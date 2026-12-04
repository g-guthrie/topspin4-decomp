/* 0x887B6808: constructor of a node with four pooled strings: base ctor ts4_addr_fn_881F7958_881F4108, clears +0x24,
 * sets the three enable bytes +0x28..+0x2a, vtable lbl_880EF3B0, constructs the strings at +0x2c/+0x38/+0x44/+0x50,
 * zeroes six vec3s at +0x5c, the words +0xa4/+0xa8 and the float +0xac. LTCG route, /Oc, context pp1_pool_primer.c.
 * Key forms (lever N grid): +0x24 stored through a pointer; last vec3 written flat with the +0xa4 store (through a
 * pointer) after .x and the +0xa8 store after .z. Name kept as fn_887B6808: fk_003.c / d1_leaf_88210000_d.c call it. */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct NmoCt_Str { u32 w[3]; } NmoCt_Str;
typedef struct NmoCt_V3 { float x, y, z; } NmoCt_V3;
typedef struct NmoCt_Self {
    const void *vt;
    u8 pad04[0x24 - 4];
    u32 f24;
    u8 b28, b29, b2a;
    u8 pad2b;
    NmoCt_Str s[4];
    NmoCt_V3 v[6];
    u32 fa4;
    u32 fa8;
    float fac;
} NmoCt_Self;
extern const void *lbl_880EF3B0[];
extern void *ts4_addr_fn_881F7958_881F4108(void *self);
extern void ts4_pool_str8_ctor_8816D1A8(NmoCt_Str *s);
static const float nmoct_zero = 0.0f;
static void nmoct_v3(NmoCt_V3 *v, float k)
{
    v->x = k;
    v->y = k;
    v->z = k;
}
NmoCt_Self *fn_887B6808(NmoCt_Self *self)
{
    ts4_addr_fn_881F7958_881F4108(self);
    { u32 *p = &self->f24; *p = 0; }
    self->b28 = 1;
    self->vt = lbl_880EF3B0;
    self->b29 = 1;
    self->b2a = 1;
    ts4_pool_str8_ctor_8816D1A8(&self->s[0]);
    ts4_pool_str8_ctor_8816D1A8(&self->s[1]);
    ts4_pool_str8_ctor_8816D1A8(&self->s[2]);
    ts4_pool_str8_ctor_8816D1A8(&self->s[3]);
    nmoct_v3(&self->v[0], nmoct_zero);
    nmoct_v3(&self->v[1], nmoct_zero);
    nmoct_v3(&self->v[2], nmoct_zero);
    nmoct_v3(&self->v[3], nmoct_zero);
    nmoct_v3(&self->v[4], nmoct_zero);
    self->v[5].x = nmoct_zero;
    { u32 *p = &self->fa4; *p = 0; }
    self->v[5].y = nmoct_zero;
    self->v[5].z = nmoct_zero;
    self->fa8 = 0;
    self->fac = nmoct_zero;
    return self;
}
