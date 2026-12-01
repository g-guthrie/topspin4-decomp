/* Q5S input r7: callback table registration, Swing_DLL.xex 0x889124A8 (LTCG /Oc). */
#include "include/ts4/ts4.h"

typedef unsigned int u32;
typedef unsigned char u8;
typedef TS4_VECTOR(u32) Ts4CbArgVec;

/* 0x28-byte registry entry (layout from the stack image built at 0x889124A8). */
typedef struct Ts4CbEntry {
    u32 hash;            /* +0x00 crc32 of the name */
    void *callback;      /* +0x04 */
    Ts4Text name;        /* +0x08 */
    int arg_b;           /* +0x14 */
    Ts4CbArgVec args;    /* +0x18 */
    u8 arg_a;            /* +0x24 */
} Ts4CbEntry;
typedef TS4_VECTOR(Ts4CbEntry) Ts4CbEntryVec;
typedef struct Ts4CbTable {
    char _pad00[8];
    Ts4CbEntryVec entries; /* +0x08 */
} Ts4CbTable;

extern void *lbl_88D458F8;
extern u32 ts4_crc32_cstr_seed_88608590(u32 seed, const char *s);
extern u8 ts4_cx50_has_key_889C70A0(void *self, u32 *key);
extern void ts4_assign_formatted_text(Ts4Text *dst, const char *text);
extern void ts4_vector_realloc_insert_88263908(Ts4CbArgVec *v, u32 *where, const u32 *val, unsigned n, unsigned char at_end);
extern void ts4_copy_ctor_text_88177300(Ts4CbEntry *dest, const Ts4CbEntry *val);
extern void ts4_vector_grow_append_881771A0(Ts4CbEntryVec *v, Ts4CbEntry *where, const Ts4CbEntry *val);
extern void ts4_object_finalize(void *p);
extern void ts4_destroy_owned_object(void *p);

/* 0x889124A8: register a named callback unless the global key set already holds its hash. */
int ts4_input_register_callback_889124A8(Ts4CbTable *self, const Ts4Text *name, void *callback, u8 arg_a,
                                          int arg_b, int arg_c)
{
    const char *s = name->first;
    u32 hash = ts4_crc32_cstr_seed_88608590(0, s);
    Ts4CbEntry e;
    if (ts4_cx50_has_key_889C70A0(lbl_88D458F8, &hash))
        return 0;
    e.hash = hash;
    e.callback = callback;
    ts4_assign_formatted_text(&e.name, s);
    e.arg_b = arg_b;
    e.args.begin = 0;
    e.args.end = 0;
    e.args.cap = 0;
    e.arg_a = arg_a;
    if (arg_c) {
        u32 c = arg_c;
        if (e.args.end == e.args.cap)
            ts4_vector_realloc_insert_88263908(&e.args, e.args.end, &c, 1, 1);
        else
            *e.args.end++ = c;
    }
    {
        Ts4CbEntryVec *v = &self->entries;
        if (v->end != v->cap) {
            ts4_copy_ctor_text_88177300(v->end, &e);
            v->end++;
        } else {
            ts4_vector_grow_append_881771A0(v, v->end, &e);
        }
    }
    ts4_object_finalize(&e.args);
    if (e.args.begin)
        ts4_destroy_owned_object(e.args.begin);
    ts4_destroy_owned_object(e.name.first);
    return 1;
}
