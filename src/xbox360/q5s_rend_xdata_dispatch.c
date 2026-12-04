/* Renderer: hand a by-value 12-byte xdata handle to the object that handles it. LTCG route, /Oc. */
#include "include/ts4/render.h"

typedef unsigned int u32;
typedef unsigned char u8;

extern Ts4RendHandle *ts4_handle_forward_88150770(Ts4RendHandle *out, Ts4RendHandle *in, u32 *key);
extern u32 *ts4_gp0_xdata_get_u32_or_default_88165E20(u32 *out, Ts4RendHandle *ref, u32 *default_value);
extern u8 ts4_gp0_xdata_get_bool_88163C60(Ts4RendHandle *ref);

#ifdef _MSC_VER
#define TS4_REND_FI static __forceinline
#else
#define TS4_REND_FI static inline
#endif

/* A handler registered by id; slot 5 takes the handle. */
typedef struct Ts4RendXdataHandler Ts4RendXdataHandler;
typedef struct Ts4RendXdataProduct Ts4RendXdataProduct;
typedef struct Ts4RendXdataProductVt {
    void *slot_00[13];
    void *(*start)(Ts4RendXdataProduct *self, int a, int b);            /* +0x34 V 887039C8 */
} Ts4RendXdataProductVt;
struct Ts4RendXdataProduct { Ts4RendXdataProductVt *vt; };
typedef struct Ts4RendXdataHandlerVt {
    void *slot_00[5];
    void *(*handle)(Ts4RendXdataHandler *self, Ts4RendHandle handle);   /* +0x14 V 887036B0; base body 887039C8 */
    void *slot_18;
    Ts4RendXdataProduct *(*make)(Ts4RendXdataHandler *self, Ts4RendHandle handle);  /* +0x1C V 887039C8 */
    void *slot_20[6];
    void *(*handle_disabled)(Ts4RendXdataHandler *self, int a);         /* +0x38 V 887039C8 */
} Ts4RendXdataHandlerVt;
struct Ts4RendXdataHandler {
    Ts4RendXdataHandlerVt *vt;
    u32 id;                             /* +0x04 V 887036B0 */
};

/* Object of 0x887036B0: a vector of handler pointers at +0x54. */
typedef struct Ts4RendXdataHandlerSet {
    char pad_0000[0x54];
    Ts4RendXdataHandler **handlers_begin;   /* +0x54 V 887036B0 */
    Ts4RendXdataHandler **handlers_end;     /* +0x58 V 887036B0 */
} Ts4RendXdataHandlerSet;

/* Global at lbl_88D45B1C: the default handler id at +0x27C. */
typedef struct Ts4RendXdataDefaults {
    char pad_0000[0x27c];
    u32 default_handler_id;             /* +0x27C V 887036B0 */
} Ts4RendXdataDefaults;
extern Ts4RendXdataDefaults *lbl_88D45B1C;

/* 0x887036B0: read the handle's u32 child 0x7E34EDF8 (default: the global default id) and pass the handle to
 * the registered handler with that id; 0 when the id is 0 or unknown. */
void *ts4_rend_xdata_dispatch_by_id_887036B0(Ts4RendXdataHandlerSet *self, Ts4RendHandle handle)
{
    u32 k_id = 0x7e34edf8;
    u32 default_id = lbl_88D45B1C->default_handler_id;
    u32 id;
    Ts4RendHandle tmp;
    ts4_gp0_xdata_get_u32_or_default_88165E20(&id, ts4_handle_forward_88150770(&tmp, &handle, &k_id), &default_id);
    if (id != 0) {
        Ts4RendXdataHandler **end = self->handlers_end;
        Ts4RendXdataHandler **it;
        for (it = self->handlers_begin; it != end; ++it) {
            Ts4RendXdataHandler *h = *it;
            if (id == h->id) return h->vt->handle(h, handle);
        }
    }
    return 0;
}

TS4_REND_FI u8 ts4_rend_handle_bool_or(Ts4RendHandle *r, u8 missing)
{
    if (r->offset == 0xfffff) return missing;
    return ts4_gp0_xdata_get_bool_88163C60(r);
}

/* 0x887039C8 (vtable slot 5 of the handler classes, e.g. lbl_880F21E8): when the handle's bool child
 * 0xF40CCD04 is set or missing, make the product for the handle and start it with (0, -1); otherwise call
 * slot 14 with 0. */
void *ts4_rend_xdata_handler_handle_887039C8(Ts4RendXdataHandler *self, Ts4RendHandle handle)
{
    u32 k_enabled = 0xf40ccd04;
    Ts4RendHandle tmp;
    if (ts4_rend_handle_bool_or(ts4_handle_forward_88150770(&tmp, &handle, &k_enabled), 1)) {
        Ts4RendXdataProduct *product = self->vt->make(self, handle);
        if (product) return product->vt->start(product, 0, -1);
        return 0;
    }
    return self->vt->handle_disabled(self, 0);
}
