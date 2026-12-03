/* Ctor of a 0x34-byte object with vtable lbl_880DD280: clear the {+4,+8,+c} header, store the vtable,
 * take the shared service (lbl_88D3E418, created by ts4_if_get_u32_lbl_88D45B38_8819A938 when null) and keep
 * its block +0x10 at +0x10, then clear/-1 the rest. Callers use the fn_ name (d1_leaf_88190000_d.c), so it
 * keeps it.
 * Store order: header stores written directly before the vtable store; the block pointer stored through
 * `self`; the remaining fields through a force-inlined helper on a sub-struct pointer (a different pointer
 * value keeps them after the +0x10 store). +0x1C is `u32 = 0xFFFFFFFF`, +0x24/+0x28 `int = -1` (two `li -1`).
 * A base-init helper for the header is 4 off (prologue/stb scheduling). LTCG route, /Oc, no context. */
typedef unsigned int u32; typedef unsigned char u8;
#ifndef _MSC_VER
#define __forceinline inline
#endif
struct Q5sNmo21HdSvc;
typedef struct Q5sNmo21HdSvcVt { void *s[4]; char *(*get_block)(struct Q5sNmo21HdSvc *); } Q5sNmo21HdSvcVt;
typedef struct Q5sNmo21HdSvc { const Q5sNmo21HdSvcVt *vt; } Q5sNmo21HdSvc;
extern Q5sNmo21HdSvc *lbl_88D3E418;
extern Q5sNmo21HdSvc *ts4_if_get_u32_lbl_88D45B38_8819A938(void);
extern char lbl_880DD280[];
typedef struct Q5sNmo21HdBase { u32 f4; u32 f8; u8 bc; u8 padd[3]; } Q5sNmo21HdBase;
typedef struct Q5sNmo21HdBody { u32 f14; u32 f18; u32 f1c; u32 f20; int f24; int f28; u32 f2c; u8 b30; } Q5sNmo21HdBody;
typedef struct Q5sNmo21HdObj {
    void *vt; Q5sNmo21HdBase base; char *data; Q5sNmo21HdBody body;
} Q5sNmo21HdObj;
static __forceinline void q5s_nmo21_hd_body(Q5sNmo21HdBody *b)
{
    b->f14 = 0;
    b->f18 = 0;
    b->f1c = 0xFFFFFFFF;
    b->f20 = 0;
    b->f24 = -1;
    b->f28 = -1;
    b->f2c = 0;
    b->b30 = 0;
}
Q5sNmo21HdObj *fn_881928F8(Q5sNmo21HdObj *self)
{
    Q5sNmo21HdSvc *s;
    self->base.f4 = 0;
    self->base.f8 = 0;
    self->base.bc = 0;
    self->vt = lbl_880DD280;
    s = lbl_88D3E418;
    if (s == 0) s = ts4_if_get_u32_lbl_88D45B38_8819A938();
    self->data = s->vt->get_block(s) + 0x10;
    q5s_nmo21_hd_body(&self->body);
    return self;
}
