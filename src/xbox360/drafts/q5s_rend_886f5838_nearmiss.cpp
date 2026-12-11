/* nearmiss: 14 off, all one register exchange (target: lis temp in r11, zero / loop index in r10; ours the
 * other way round); instruction sequence identical otherwise. Tried: C out-pointer form, value return with a
 * ctor (with and without an empty dtor), member function, all six orders of the default stores, for / while /
 * do loops, unsigned index, key local, static const default. */
typedef unsigned int u32;
struct Ts4RendHandleV { u32 node, offset, extra; Ts4RendHandleV() : node(0), offset(0xFFFFF), extra(0) {} };
struct Ts4RendHandleSlot { u32 key; Ts4RendHandleV h; };    /* 0x10 bytes, table of 30, key 0 ends it */
/* 0x886F5838: look a key up in a 30-slot handle table; the default handle {0, 0xFFFFF, 0} when absent. */
extern "C" Ts4RendHandleV ts4_rend_handle_table_find_886F5838(u32 key, Ts4RendHandleSlot *tbl)
{
    Ts4RendHandleV r;
    for (int i = 0; i < 30; i++) {
        if (tbl[i].key == 0) break;
        if (tbl[i].key == key) { r = tbl[i].h; break; }
    }
    return r;
}
