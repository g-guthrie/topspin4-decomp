/* nearmiss: 31 off; regalloc: target keeps h in r4 and obj in r11, ours loads obj into r4 (mr r10,r4; lwz r4,0(r4)). Insensitive to init order, C++ ctor/IsNull/virtual form and perm_auto (115 candidates). Retry once another struct-return virtual forwarder (vtable +0x78) is matched for its source shape. */
/* Object handles {object, id (0xFFFFF = none), extra} resolved through the object's vtable
 * (eng subsystem, Q5S round 3). */
typedef unsigned int u32;
typedef unsigned char u8;

#ifndef _MSC_VER
#define __forceinline inline
#endif

struct Ts4HObj;
typedef struct Ts4Handle { struct Ts4HObj *obj; u32 id; u32 extra; } Ts4Handle;
typedef struct Ts4HObjVtbl {
    void *slots[30];
    Ts4Handle (*resolve)(struct Ts4HObj *self, const Ts4Handle *h, u32 arg, u32 flags);   /* +0x78 */
} Ts4HObjVtbl;
typedef struct Ts4HObj { const Ts4HObjVtbl *vt; } Ts4HObj;

static __forceinline u8 ts4_handle_is_null(const Ts4Handle *h)
{
    return h->obj == 0 || h->id == 0xFFFFF;
}

/* 0x88610620 */
Ts4Handle ts4_handle_resolve_88610620(const Ts4Handle *h, u32 arg)
{
    Ts4Handle r;
    r.obj = 0;
    r.id = 0xFFFFF;
    r.extra = 0;
    if (!ts4_handle_is_null(h))
        r = h->obj->vt->resolve(h->obj, h, arg, 0);
    return r;
}
