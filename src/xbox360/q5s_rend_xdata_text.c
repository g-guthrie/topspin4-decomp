/* Renderer xdata text writer. LTCG route, /Oc. */
#include "include/ts4/render.h"
typedef unsigned int u32;
typedef unsigned char u8;
extern Ts4RendHandle *ts4_handle_forward_88610A48(Ts4RendHandle *out, Ts4RendHandle *in, u32 *key);
extern Ts4RendHandle *ts4_handle_forward_88150770(Ts4RendHandle *out, Ts4RendHandle *in, u32 *key);
/* Owned character range (begin, end, capacity). */
typedef struct Ts4RendText { char *begin; char *end; char *cap; } Ts4RendText;
extern void ts4_assign_formatted_text(Ts4RendText *dst, const char *text);
extern void ts4_destroy_owned_object(void *p);
/* Node object behind Ts4RendHandle.node as the text accessors use it. */
typedef struct Ts4RendTextNode Ts4RendTextNode;
typedef struct Ts4RendTextNodeVtbl {
    void *slots_00[0x2C / 4];
    void (*write)(Ts4RendTextNode *self, Ts4RendHandle *ref, u32 offset, const char *data, int size); /* +0x2C */
    void *slots_30[(0x50 - 0x30) / 4];
    const char *(*read)(Ts4RendTextNode *self, Ts4RendHandle *ref, u32 offset, int flag); /* +0x50 */
} Ts4RendTextNodeVtbl;
struct Ts4RendTextNode { Ts4RendTextNodeVtbl *vt; };
/* Object holding its xdata handle at +8. */
typedef struct Ts4RendXdataOwner { char pad_0000[8]; Ts4RendHandle handle; } Ts4RendXdataOwner;
#ifdef _MSC_VER
#define TS4_REND_FI static __forceinline
#else
#define TS4_REND_FI static inline
#endif
TS4_REND_FI u8 ts4_rend_handle_invalid(Ts4RendHandle *r)
{
    return (u32)r->node == 0 || r->offset == 0xfffff;
}
/* 0x88722520: store a string in child `key` of the owner's group child 0xC89E3217. The current text is
 * read first (slot +0x50) into a temporary string, then the new bytes including the terminator are written
 * (slot +0x2C). The by-value string argument is released here. */
void ts4_rend_xdata_set_text_88722520(Ts4RendXdataOwner *self, u32 key, Ts4RendText *text)
{
    u32 k_group = 0xC89E3217;
    Ts4RendHandle value;
    {
        Ts4RendHandle group;
        ts4_handle_forward_88150770(&value, ts4_handle_forward_88610A48(&group, &self->handle, &k_group), &key);
    }
    if (!ts4_rend_handle_invalid(&value)) {
        Ts4RendText old;
        Ts4RendTextNode *node = (Ts4RendTextNode *)(unsigned long)(u32)value.node;
        ts4_assign_formatted_text(&old, node->vt->read(node, &value, value.offset, 1));
        node = (Ts4RendTextNode *)(unsigned long)(u32)value.node;
        node->vt->write(node, &value, value.offset, text->begin, (int)(text->end - text->begin) + 1);
        ts4_destroy_owned_object(old.begin);
    }
    ts4_destroy_owned_object(text->begin);
}
