/* World subsystem, round 5: hash selection from a record table (C++, LTCG, /Oc). */
#include "include/ts4/ts4.h"

typedef unsigned int u32;

extern "C" char lbl_880D082C[];
/* 0x884F1D68 (unmatched, called by symbol): nonzero when the lookup is handled elsewhere. */
extern "C" u32 ts4_if_call_seq_fn_88582680_884F1D68(int a0, u32 a1, int a2, const char *a3, void *a4, void *a5, int a6);

/* Non-POD so it is returned through the hidden result pointer (stw to r3, mr r3 at exit). */
struct Q5R5Hash { u32 v; Q5R5Hash(u32 x) : v(x) {} };
/* 0x28-byte table entry: top nibble of +0x10 is the entry class, +0x20 the kind. */
struct Q5R5KindEnt { char p0[0x10]; u32 flags; char p14[0xc]; int kind; char p24[4]; };
struct Q5R5KindTab { int n; Q5R5KindEnt *ents; };
struct Q5R5KindObj { char p0[0x48]; Q5R5KindTab *tab; char p4c[4]; };

/* 0x888C53D8: start from def; unless the 0x884F1D68 query (key a, object +0x4c, table) claims it, look at the
 * first table entry and, when its class nibble is 1, replace the hash by kind: 1 -> 0xE95035A9,
 * 2 -> 0x6127B0EC, anything else -> 0x26296DD2. The loop runs once (index 0 only). */
extern "C" Q5R5Hash ts4_world_kind_hash(Q5R5KindObj *o, u32 a, u32 def)
{
    Q5R5Hash h(def);
    if (ts4_if_call_seq_fn_88582680_884F1D68(0, a, 1, lbl_880D082C, (char *)o + 0x4c, o->tab, 0) == 0) {
        for (u32 i = 0; i < 1; i++) {
            Q5R5KindEnt *e = &o->tab->ents[i];
            if (i == 0 && (unsigned char)(e->flags >> 28) == 1) {
                switch (e->kind) {
                case 1: h.v = 0xe95035a9; break;
                case 2: h.v = 0x6127b0ec; break;
                default: h.v = 0x26296dd2; break;
                }
            }
        }
    }
    return h;
}
