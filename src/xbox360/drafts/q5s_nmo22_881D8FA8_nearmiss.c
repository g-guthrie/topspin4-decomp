/* nearmiss: 28 off (LTCG /Oc); nmo22 2026-12-03. 0x881D8FA8: ctor: +4 = 0, vtable lbl_880E8618,
 * +8/+0xA u16 = 0, +0xC = empty wide string from lbl_88D3E414 (fn_8819A9D8 when null; vt slot 4 + 0x10),
 * +0x10/+0x14 = 0, top two bits of +0x18 = 1.
 * Residue: target loads the string service straight into r3 with self already in r31 (stores after it go
 * through r31) and stores +0xC/+0x10 before loading +0x18; ours keeps self in r3, adds mr r3,r11 and hoists
 * the +0x18 load (size 0x98 vs 0x94).
 * Tried: inline string-init helper, service load before/after the vtable store, pointer-local stores
 * (lever N on vt, +0x10, bitfield), C++ class ctor with member string ctor (init list and body).
 * check: work/q5/tmp_nm/nmo22/chk.sh <this> fn_881D8FA8=0x881D8FA8 --flags /Oc */
typedef unsigned int u32;
struct Q5sNmo22WsSvc;
typedef struct Q5sNmo22WsSvcVt { void *s[4]; unsigned short *(*get_block)(struct Q5sNmo22WsSvc *); } Q5sNmo22WsSvcVt;
typedef struct Q5sNmo22WsSvc { const Q5sNmo22WsSvcVt *vt; } Q5sNmo22WsSvc;
extern Q5sNmo22WsSvc *lbl_88D3E414;
extern Q5sNmo22WsSvc *fn_8819A9D8(void);
extern const void *lbl_880E8618[];
typedef struct Q5sNmo22WsObj {
    const void *vt;
    u32 f4;
    unsigned short f8, fa;
    unsigned short *str;
    u32 f10, f14;
    u32 mode : 2;
    u32 rest : 30;
} Q5sNmo22WsObj;
Q5sNmo22WsObj *fn_881D8FA8(Q5sNmo22WsObj *self)
{
    Q5sNmo22WsSvc *s;
    self->f4 = 0;
    s = lbl_88D3E414;
    self->vt = lbl_880E8618;
    self->f8 = 0;
    self->fa = 0;
    if (s == 0) s = fn_8819A9D8();
    self->str = (unsigned short *)((char *)s->vt->get_block(s) + 0x10);
    self->f10 = 0;
    self->f14 = 0;
    self->mode = 1;
    return self;
}
