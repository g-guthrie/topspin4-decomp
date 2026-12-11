/* Swing_DLL.xex 0x887F49B8 (anlz): with the manager lbl_88D45930 present, run the kind-specific refresh
 * (kind 0x39A2A9F0: 887F2AF0 when flag +0x49 is clear, or when the level is not 0x383 and above the
 * config limit; kind 0x6C333F1D: 887EFF80 when flag +0x4B is clear), copy the config limit (+0x5C ->
 * +0x25C) into the level, then: with flag +0x49 and the manager dirty byte (+0x142) set, clear it, erase
 * every 8-byte record whose count is 0 from the manager list vector (+0x20 -> +0x3C) and add 0xFFFF to
 * the 16-bit count of the rest; otherwise with flag +0x4B call vslot 9 on every child captured at entry
 * (+0x78..+0x7C). Plain route.
 * Codegen notes: list and last are cached locals re-read after each erase; a block-local
 * `Vec *v = &list->items` in the erase branch gives the first-then-last load order at loop entry; the
 * count pass uses its own block-local iterator. */
#ifndef _MSC_VER
#define __forceinline inline
#endif
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef struct Elem { u16 count; u16 b; u16 c; u16 d; } Elem;
typedef struct Vec { Elem *first; Elem *last; Elem *end; } Vec;
typedef struct List { char p0[0x3c]; Vec items; } List;
typedef struct Mgr { char p0[0x20]; List *list; char p24[0x11e]; u8 dirty; } Mgr;
typedef struct Obj Obj;
typedef struct ObjVt { void *slot[9]; void (*refresh)(Obj *o); } ObjVt;
struct Obj { ObjVt *vt; };
typedef struct Cfg { char p0[0x25c]; u32 limit; } Cfg;
typedef struct Self {
    char p0[0x38];
    u32 level;
    u32 kind;
    char p40[9];
    u8 f49;
    u8 f4a;
    u8 f4b;
    char p4c[0x10];
    Cfg *cfg;
    char p60[0x18];
    Obj **first;
    Obj **last;
} Self;
extern Mgr *lbl_88D45930;
void ts4_anlz_flush_sources_887F2AF0(Self *self);
void ts4_loop_get_u32_off7c_887EFF80(Self *self);
void ts4_anlz_node_sync_level_887F49B8(Self *self);
static __forceinline Elem *copy(Elem *first, Elem *last, Elem *dest)
{
    int n;
    for (n = last - first; n > 0; --n) {
        *dest = *first;
        ++first;
        ++dest;
    }
    return dest;
}
static __forceinline void erase(Vec *v, Elem *where)
{
    if (where + 1 != v->last)
        copy(where + 1, v->last, where);
    --v->last;
}
void ts4_anlz_node_sync_level_887F49B8(Self *self)
{
    Mgr *mgr = lbl_88D45930;
    if (mgr) {
        Obj **it = self->first;
        Obj **end = self->last;
        if (self->kind == 0x39A2A9F0) {
            if (!self->f49) {
                ts4_anlz_flush_sources_887F2AF0(self);
            } else if (self->level != 0x383 && self->level > self->cfg->limit) {
                ts4_anlz_flush_sources_887F2AF0(self);
            }
        } else if (self->kind == 0x6C333F1D) {
            if (!self->f4b)
                ts4_loop_get_u32_off7c_887EFF80(self);
        }
        self->level = self->cfg->limit;
        if (self->f49) {
            if (mgr->dirty) {
                Elem *e;
                List *list = mgr->list;
                Elem *last;
                mgr->dirty = 0;
                e = list->items.first;
                last = list->items.last;
                while (e != last) {
                    if (e->count == 0) {
                        Vec *v = &list->items;
                        erase(v, e);
                        list = mgr->list;
                        last = list->items.last;
                    } else {
                        ++e;
                    }
                }
                {
                    Elem *q;
                    for (q = list->items.first; q != last; ++q)
                        q->count += 0xFFFF;
                }
            }
        } else if (self->f4b) {
            Obj **p;
            for (p = it; p != end; ++p)
                (*p)->vt->refresh(*p);
        }
    }
}
