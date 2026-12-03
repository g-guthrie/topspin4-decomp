/* nearmiss: 12 off (LTCG /Oc); nmo22 2026-12-03. 0x881D6CA0: ctor: base ctor ts4_addr_fn_881F7958_881F4108,
 * vtable lbl_880E8588, zero +0x24..+0x38, +0x3C/+0x3D, +0x5C, +0x70, +0x74..+0x80; +0x60 = 1; +0x64 = -1;
 * +0x68 = g_ts4_script_constants[293]. d1_leaf_881D0000_d.c and fk_002.c call it as fn_881D6CA0.
 * Residue: scheduling only. Target: lis vtable before lis constants, vtable address in r9 and constants
 * base in r8, constant load between the +0x2C and +0x30 stores, stfs after +0x38. With the plain store
 * after +0x38 (a.c, 10 off) the constants lis comes first; loading the constant into a local after the
 * vtable store (this file, k.c) fixes the lis order but schedules the load too early and swaps r8/r9.
 * Tried: extern declaration order, lever N on the vtable store, constants pointer local, pp1_pool_primer.c
 * context, eight placements of the +0x68 store or of the local load (work/q5/tmp_nm/nmo22/ob),
 * perm_auto --targeted on k.c: 511 candidates, best 10 (swap+alias), no match.
 * check: work/q5/tmp_nm/nmo22/chk.sh <this> fn_881D6CA0=0x881D6CA0 --flags /Oc */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo22ObObj {
    const void *vt;
    u8 pad04[0x24 - 0x04];
    u32 f24, f28, f2c, f30, f34, f38;
    u8 b3c, b3d;
    u8 pad3e[0x5c - 0x3e];
    u32 f5c;
    u8 b60;
    u8 pad61[3];
    int f64;
    float f68;
    u8 pad6c[4];
    u8 b70;
    u8 pad71[3];
    u32 f74, f78, f7c, f80;
} Q5sNmo22ObObj;
extern char lbl_880E8588[];
extern const float g_ts4_script_constants[];
void ts4_addr_fn_881F7958_881F4108(Q5sNmo22ObObj *o);
Q5sNmo22ObObj *fn_881D6CA0(Q5sNmo22ObObj *self)
{
    float v;
    ts4_addr_fn_881F7958_881F4108(self);
    self->vt = lbl_880E8588;
    v = g_ts4_script_constants[293];
    self->f24 = 0;
    self->f28 = 0;
    self->f2c = 0;
    self->f30 = 0;
    self->f34 = 0;
    self->f38 = 0;
    self->f68 = v;
    self->b3c = 0;
    self->b3d = 0;
    self->f5c = 0;
    self->b60 = 1;
    self->f64 = -1;
    self->b70 = 0;
    self->f74 = 0;
    self->f78 = 0;
    self->f7c = 0;
    self->f80 = 0;
    return self;
}
