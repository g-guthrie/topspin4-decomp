/* Swing_DLL.xex 0x887C7BD0: stores the control's level; when the control is active, looks key 0xD2284DB4 up in
 * the display's name map and forwards the named slot's target with its stored value to 0x886FFB60.
 * Plain route, /Oc. The slot table is read again through the global at the use
 * (lbl_88D45AD4->reg->slots[idx]); reusing the registry pointer flips the slot address add.
 * Supersedes drafts/me_887C7BD0_nearmiss.c. */
#ifndef _MSC_VER
#define __forceinline inline
#endif
#include "include/ts4/render.h"
typedef struct CtlLevelTarget { char pad_00[0x18]; float value; } CtlLevelTarget;
typedef struct CtlLevelSlot { char pad_00[8]; CtlLevelTarget *target; char pad_0c[0x120 - 0xc]; } CtlLevelSlot;
typedef struct CtlLevelRegistry { char pad_00[4]; Ts4RendNameMap names; char pad_0c[0x18]; CtlLevelSlot *slots; } CtlLevelRegistry;
typedef struct CtlLevelDisplay { char pad_00[0x2c]; CtlLevelRegistry *reg; } CtlLevelDisplay;
typedef struct CtlLevel { char pad_00[0x71]; unsigned char active; char pad_72[0xe]; float level; } CtlLevel;
extern CtlLevelDisplay *lbl_88D45AD4;
extern void fn_886FFB60(CtlLevelTarget *t, float v);
static __forceinline Ts4RendNameEntry *name_find(Ts4RendNameEntry *it, Ts4RendNameEntry *end, unsigned int key)
{
    for (; it != end; ++it) {
        if (it->key == key) break;
    }
    return it;
}
static __forceinline int name_lookup(Ts4RendNameMap *map, unsigned int key)
{
    Ts4RendNameEntry *end = map->end;
    Ts4RendNameEntry *it = name_find(map->begin, end, key);
    int idx = -1;
    if (it != end) idx = it->value;
    return idx;
}
void ts4_ctl_set_level_887C7BD0(CtlLevel *c, float level)
{
    c->level = level;
    if (c->active) {
        CtlLevelRegistry *r = lbl_88D45AD4->reg;
        int idx = name_lookup(&r->names, 0xD2284DB4u);
        if (idx != -1) {
            CtlLevelTarget *t = lbl_88D45AD4->reg->slots[idx].target;
            fn_886FFB60(t, t->value);
        }
    }
}
