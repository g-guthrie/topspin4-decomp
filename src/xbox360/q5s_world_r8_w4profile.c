/* World subsystem, round 8 (solver w4): profile kind hash (LTCG, /Oc). */
#include "include/ts4/ts4.h"
typedef unsigned int u32;
extern char lbl_880D082C[];
extern u32 ts4_if_call_seq_fn_88582680_884F1D68(int a0, u32 a1, int a2, const char *a3, void *a4, void *a5, int a6);
/* 0xB0-byte pad sign-in record (rel array at +0x1C). */
struct W4Sign { char p0[0xc]; int slot; char p10[0xa]; unsigned char signed_in; char p1b[0xb0 - 0x1b]; };
struct W4KindEnt { char p0[0x10]; u32 flags; char p14[0xc]; int kind; char p24[4]; };
struct W4KindTab { int n; struct W4KindEnt *ents; };
struct W4Prof { u32 hash; char p4[0x60]; };
struct W4Store { char p0[0x1a4]; Ts4RelArray profs; };
struct W4Obj { char p0[0x1c]; Ts4RelArray *signin; struct W4Store *store; char p24[0x24]; struct W4KindTab *tab; char p4c[4]; };

static struct W4Prof *w4_prof(Ts4RelArray *a, int i) { return (struct W4Prof *)((char *)a + a->offset) + i; }
/* 0x888CB278: for a signed-in pad (< 4) whose 0x884F1D68 query does not claim it, look at the first entry of the
 * record table and, when its class nibble is 1, store the kind hash (1 -> 0xE95035A9, 2 -> 0x6127B0EC, else
 * 0x26296DD2) into the pad's profile slot of the store's 0x64-byte record array (+0x1A4). Same table walk as
 * 0x888C53D8 (q5s_world_r5_kind_hash.cpp). */
void ts4_world_profile_kind_888CB278(struct W4Obj *o, u32 idx)
{
    struct W4Sign *s = TS4_REL_AT(struct W4Sign, o->signin, idx);
    int slot;
    u32 i;
    if (!s->signed_in || !o->tab)
        return;
    slot = s->slot;
    if (idx >= 4)
        return;
    if (ts4_if_call_seq_fn_88582680_884F1D68(0, idx, 1, lbl_880D082C, (char *)o + 0x4c, o->tab, 0) != 0)
        return;
    for (i = 0; i < 1; i++) {
        struct W4KindEnt *e = &o->tab->ents[i];
        if (i == 0 && (unsigned char)(e->flags >> 28) == 1) {
            int k = e->kind;
            if (k != 1) {
                if (k != 2)
                    w4_prof(&o->store->profs, slot)->hash = 0x26296dd2;
                else
                    w4_prof(&o->store->profs, slot)->hash = 0x6127b0ec;
            } else
                w4_prof(&o->store->profs, slot)->hash = 0xe95035a9;
        }
    }
}
