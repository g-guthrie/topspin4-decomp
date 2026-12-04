/* nmo13 2026-12-02: two record helpers in the link-table object (Swing_DLL.xex 0x8860B180, 0x8860B1E0).
 *   0x8860B180: when name equals lbl_880F7610 (same string as ts4_name_dispatch_clear_88616E58 in cx13_core_b.c),
 *               step the cursor at +0x18 to its entry's 20-bit upper link (top of the word at +4 of the 16-byte entry
 *               in the owner's table at +0x1c). strcmp is the inline intrinsic.
 *   0x8860B1E0: constructor of the record whose vtable is lbl_880F7D58 (slot 1 is ts4_record_bind_8861D8E8):
 *               links at +0xc..+0x18 = 0xFFFFF (null id), counters zero, +0x28 = 20.
 *               The f8 and f10 stores go through pointers (lever N) to keep the target's li 20 slot.
 * Route: LTCG /Oc, no context. */
typedef unsigned int u32;
typedef unsigned char u8;
#ifdef _MSC_VER
#pragma intrinsic(strcmp)
extern int strcmp(const char *, const char *);
#else
#include <string.h>
#endif

/* ---- 0x8860B180 ---- */
extern char lbl_880F7610[];
typedef struct Q5sNmo13CurEnt { u32 w0; u32 up : 20; u32 lo : 12; u32 w8; u32 wc; } Q5sNmo13CurEnt;
typedef struct Q5sNmo13CurOwn { u8 pad[0x1c]; Q5sNmo13CurEnt *ents; } Q5sNmo13CurOwn;
typedef struct Q5sNmo13Cur { u32 pad0; Q5sNmo13CurOwn *owner; u8 pad8[0x10]; u32 idx; } Q5sNmo13Cur;

void ts4_cursor_step_up_if_named_8860B180(Q5sNmo13Cur *self, const char *name)
{
    if (strcmp(name, lbl_880F7610) == 0)
        self->idx = self->owner->ents[self->idx].up;
}

/* ---- 0x8860B1E0 ---- */
extern char lbl_880F7D58[];
typedef struct Q5sNmo13LRec {
    void *vt; u32 parent; u8 f8; u8 p9[3];
    u32 fc, f10, f14, f18;  /* links, 0xFFFFF = none */
    u32 f1c, f20, f24, cap, f2c;
} Q5sNmo13LRec;

void ts4_record_ctor_8860B1E0(Q5sNmo13LRec *o)
{
    o->parent = 0;
    { u8 *q = &o->f8; *q = 0; }
    o->vt = lbl_880F7D58;
    o->fc = 0xfffff;
    { u32 *q = &o->f10; *q = 0xfffff; }
    o->f14 = 0xfffff;
    o->f18 = 0xfffff;
    o->f1c = 0;
    o->f20 = 0;
    o->f24 = 0;
    o->cap = 0x14;
    o->f2c = 0;
}
