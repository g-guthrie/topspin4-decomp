/* nmo5 2026-12-02: still 8 off; tried owner=0 through a pointer to it (lever N, 3 orders), memcpy zero (lever D), owner as [1] array and as a one-member struct, comma assignment inside the &owner argument (with/without display), a local handle copy, early return on !owner: all 8. */
/* nearmiss: 8 off; register numbering only: target numbers the lbl_88D45AD4 address (lis r11) before the 0 stored to the out slot (li r9), ours the reverse. Tried: decl/statement order, inline find helper, C++ ctor-initialised out pointer, plain route. 2026-12-01: an owner_of(handle) helper taking the handle by value or by address gives 9 off. */
/* Renderer: display layers of the object an xdata handle resolves to. LTCG route, /Oc. */
#include "include/ts4/render.h"

/* Object resolved from a handle by 0x886FE3D0: its layer-table slot at +0x18. */
typedef struct Ts4RendLayerOwner {
    char pad_0000[0x18];
    int slot;               /* +0x18 V 88701E80 */
} Ts4RendLayerOwner;

extern Ts4RendDisplay *lbl_88D45AD4;    /* g_Display */
extern int ts4_if_get_fn_88150770_886FE3D0(Ts4RendHandle handle, Ts4RendLayerOwner **out);

/* 0x88701E80: for every layer of the object the handle resolves to, set +0x8E to `value` and +0xA4 to -1. */
void ts4_rend_xdata_set_layers_value_88701E80(Ts4RendHandle handle, int value)
{
    Ts4RendDisplay *display = lbl_88D45AD4;
    Ts4RendLayerOwner *owner = 0;
    ts4_if_get_fn_88150770_886FE3D0(handle, &owner);
    if (owner) {
        Ts4RendLayerLink *link = display->layer_table->heads[owner->slot];
        for (; link; link = link->next) {
            Ts4RendLayer *layer = &display->layers[link->layer];
            layer->value_8e = (short)value;
            layer->state_a4 = -1;
        }
    }
}
