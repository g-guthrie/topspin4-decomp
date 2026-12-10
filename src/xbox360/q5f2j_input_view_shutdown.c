/* Swing_DLL.xex 0x88914CF0 (input): shut down an active (+0x14) view object: virtual slot 5, release the
 * texture sets (+0x4C) and the object at +0x108, drop the owned reference (+0x124/+0x128), clear the state
 * (+0x48, +0x14, +0x15), push the root's null key (+0x27C) to the xdata value 0xFE11D138 of the handle at
 * +0x3C when the handle is valid, and clear the device (root +0x114) with flags 0x3F to lbl_880FC650.
 * Plain route.
 * Codegen notes: the validity test runs on a 16-byte block-local copy of the handle (shares the colour's
 * slot; a 12-byte copy shares the resolve argument's slot instead); the reference test reads
 * self->ref while the release goes through a block-local pointer (gives the reload of the word); the
 * value is read before the handle copy and the type word (`val; h; type` statement order). */
#include "vx1_vector.h"
#ifndef _MSC_VER
#define __forceinline inline
#endif
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5f2jVsHandle { u32 a, b, c; } Q5f2jVsHandle;
typedef union Q5f2jVsHandleSlot { Q5f2jVsHandle h; u32 w[4]; } Q5f2jVsHandleSlot; /* 16-byte temporary */
typedef struct Q5f2jVsXref { u32 node, offset, extra; } Q5f2jVsXref;
typedef struct Q5f2jVsOwner Q5f2jVsOwner;
typedef struct Q5f2jVsRes Q5f2jVsRes;
typedef union Q5f2jVsRef { int id; Q5f2jVsRes *res; } Q5f2jVsRef;
struct Q5f2jVsOwnerVt { void *slot[22]; void (*release)(Q5f2jVsOwner *o, Q5f2jVsRef *ref); };
struct Q5f2jVsOwner { struct Q5f2jVsOwnerVt *vt; };
struct Q5f2jVsRes { void *vt; Q5f2jVsOwner *owner; };
typedef struct Q5f2jVsSelf Q5f2jVsSelf;
struct Q5f2jVsSelfVt { void *slot[5]; void (*stop)(Q5f2jVsSelf *self); };
struct Q5f2jVsSelf {
    struct Q5f2jVsSelfVt *vt;
    char p4[0x10];
    u8 active, b15;
    char p16[0x26];
    Q5f2jVsHandle handle;
    u32 f48;
    char tex[0xbc];
    void *f108;
    char p10c[0x18];
    void *owned;
    Q5f2jVsRef ref;
};
typedef struct Q5f2jVsApp { char p0[0x114]; void *dev; } Q5f2jVsApp;
typedef struct Q5f2jVsRoot { char p0[0x27c]; u32 null_key; } Q5f2jVsRoot;
extern Q5f2jVsApp *lbl_88D45A4C;
extern Q5f2jVsRoot *lbl_88D45B1C;
extern const __vector4 lbl_880FC650;
extern const float g_ts4_script_constants[];
extern void ts4_tex_sets_release_8890C930(void *t);
extern void fn_88B08970(void *p);
extern void ts4_registry_dispatch_888860A0(void *p);
extern Q5f2jVsXref *ts4_handle_forward_88150770(Q5f2jVsXref *out, void *handle, u32 *type_hash);
extern u32 ts4_get_u32_off0_8822AFE8(void *obj, u32 *val);
extern void fn_8828FA98(void *dev, u32 flags, void *rects, void *color, float z);
void ts4_input_view_shutdown_88914CF0(Q5f2jVsSelf *self);
static __forceinline u8 q5f2j_vs_invalid(const Q5f2jVsHandle *h)
{
    return h->a == 0 || h->b == 0xfffff;
}

void ts4_input_view_shutdown_88914CF0(Q5f2jVsSelf *self)
{
    void *dev;
    u8 bad;
    if (!self->active)
        return;
    self->vt->stop(self);
    dev = lbl_88D45A4C->dev;
    ts4_tex_sets_release_8890C930(self->tex);
    fn_88B08970(self->f108);
    if (self->owned) {
        if (self->ref.id == 0)
            ts4_registry_dispatch_888860A0(self->owned);
        else {
            Q5f2jVsRef *ref = &self->ref;
            ref->res->owner->vt->release(ref->res->owner, ref);
        }
        self->ref.id = 0;
        self->owned = 0;
    }
    self->f48 = 0;
    self->active = 0;
    self->b15 = 0;
    { Q5f2jVsHandleSlot t; t.h = self->handle; bad = q5f2j_vs_invalid(&t.h); }
    if (!bad) {
        Q5f2jVsHandle h;
        u32 type, val;
        Q5f2jVsXref r;
        val = lbl_88D45B1C->null_key;
        h = self->handle;
        type = 0xFE11D138;
        ts4_get_u32_off0_8822AFE8(ts4_handle_forward_88150770(&r, &h, &type), &val);
    }
    {
        __vector4 col = lbl_880FC650;
        fn_8828FA98(dev, 0x3f, 0, &col, g_ts4_script_constants[0]);
    }
}
