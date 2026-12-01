/* Renderer: "is the bound data handle usable" tests on a handle binding. LTCG route, /Oc. */
#include "include/ts4/render.h"
typedef unsigned int u32;
typedef unsigned char u8;

/* Ts4RendHandle with the empty destructor the original value type has (it makes the compiler keep a dead
 * "temporary constructed" flag, li r10,0, in the && expression). */
struct Ts4RendHandleVal : Ts4RendHandle {
    bool missing() const { return node == 0 || offset == TS4_REND_HANDLE_NO_OFFSET; }
    ~Ts4RendHandleVal() {}
};

/* Handle source: only vtable slot 7 (+0x1C) is known. */
struct Ts4RendHandleSource {
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual Ts4RendHandleVal get_handle();  /* +0x1C V 886EF330 */
};

struct Ts4RendHandleBinding {
    Ts4RendHandleSource *source;    /* +0x00 V 886EF330 */
    char pad_0004[8];
    u8 enabled_c;                   /* +0x0C V 886EF3B8 */
    u8 enabled_d;                   /* +0x0D V 886EF330 */
};

/* 0x886EF330: flag +0x0D is set and the source's handle has a node and an offset. */
extern "C" bool ts4_rend_binding_ready_d_886EF330(Ts4RendHandleBinding *self)
{
    return self->enabled_d && !self->source->get_handle().missing();
}

/* 0x886EF3B8: the same test for flag +0x0C. */
extern "C" bool ts4_rend_binding_ready_c_886EF3B8(Ts4RendHandleBinding *self)
{
    return self->enabled_c && !self->source->get_handle().missing();
}
