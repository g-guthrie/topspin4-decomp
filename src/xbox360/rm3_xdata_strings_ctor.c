/* 0x886E9DC8: constructor of the renderer xdata node that owns five strings (next to the cloth module).
 * Runs the shared base initialiser fn_88627EC0 with the 12-byte handle, allocates the five 12-byte
 * string objects (0x3C bytes from the lbl_88D45B38 heap), constructs each, keeps them at +0x1C and
 * fills them from the record the handle resolves to (ts4_rend_xdata_read_strings_886E9CF0). */
#include "include/ts4/render.h"

typedef unsigned int u32;
typedef struct Rm3RendString { char pad[0xC]; } Rm3RendString;
typedef struct Rm3RendStrings5 { Rm3RendString s[5]; } Rm3RendStrings5;
typedef struct Rm3XdataNode {
    char pad00[0x1C];
    Rm3RendStrings5 *strings;  /* +0x1C */
} Rm3XdataNode;

extern void *lbl_88D45B38;
extern void *fn_88627EC0(void *object, Ts4RendHandle value);
extern void *ts4_node_dispatch_with_target_88613268(void *heap, u32 size, u32 alignment, u32 flags, u32 pool);
extern void ts4_pool_str8_ctor_8816D1A8(Rm3RendString *s);
extern void ts4_rend_xdata_read_strings_886E9CF0(Rm3RendStrings5 *out, Ts4RendHandle handle);

static __inline Rm3RendStrings5 *rm3_strings5_ctor(Rm3RendStrings5 *p)
{
    ts4_pool_str8_ctor_8816D1A8(&p->s[0]);
    ts4_pool_str8_ctor_8816D1A8(&p->s[1]);
    ts4_pool_str8_ctor_8816D1A8(&p->s[2]);
    ts4_pool_str8_ctor_8816D1A8(&p->s[3]);
    ts4_pool_str8_ctor_8816D1A8(&p->s[4]);
    return p;
}

void rm3_xdata_strings_ctor_886E9DC8(Rm3XdataNode *self, Ts4RendHandle handle)
{
    Rm3RendStrings5 *p;
    fn_88627EC0(self, handle);
    p = (Rm3RendStrings5 *)ts4_node_dispatch_with_target_88613268(lbl_88D45B38, 0x3C, 4, 0, 0);
    self->strings = p != 0 ? rm3_strings5_ctor(p) : 0;
    ts4_rend_xdata_read_strings_886E9CF0(self->strings, handle);
}
