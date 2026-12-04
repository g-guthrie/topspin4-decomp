/* nearmiss: 53 off, size 0xe0 vs 0xdc (an int fa/fb variant was size-correct, 46 off); blocker: target reloads nodes->offset for the second node and keeps the first hash unextended, ours CSEs the load and copies the hash (mr). Sister of matched 0x886FACC8 (q5s_rend_node_pair.c); needs the original's accessor shape for the second node lookup. */
#include "include/ts4/containers.h"
typedef unsigned int u32;
typedef struct Node20 { char pad[0x18]; u32 kind; char pad2[4]; } Node20;
typedef struct Pair { u32 a, b; } Pair;
typedef struct Ent10 { int rel; char pad[0xC]; } Ent10;
typedef struct Data {
    char pad[0x44];
    Ts4RelArray nodes;      /* +0x44 */
    char pad4c[4];
    Ts4RelArray ents;       /* +0x50 */
} Data;
typedef struct Owner { char pad[0x10]; Ts4RelArray mask; char pad18[0x208]; int index; } Owner;
typedef struct Obj { char pad[0x94]; Owner *owner; Data *data; } Obj;
typedef unsigned char u8;
typedef struct Obj2 { char pad[0x3C]; Owner *owner; Data *data; } Obj2;
static __inline char *rel_base(Ts4RelArray *a) { return (char *)a + a->offset; }
static __inline u32 node_kind2(Ts4RelArray *nodes, u32 i) { return ((Node20 *)rel_base(nodes) + i)->kind; }
static __inline u8 owner_masked(Owner *w, u32 i) { return ((u8 *)rel_base(&w->mask))[i]; }
static __inline Pair *ent_pair2(Data *d, Owner *w)
{
    Ent10 *e = (Ent10 *)rel_base(&d->ents) - w->index;
    return (Pair *)rel_base((Ts4RelArray *)&e[1].rel);
}
static __inline u8 live(Ts4RelArray *nodes, Owner *w, u32 i) { return node_kind2(nodes, i) == 0x64A3FAF1u && !owner_masked(w, i); }
static __inline u8 live2(Ts4RelArray *nodes, Owner *w, u32 i) { if (node_kind2(nodes, i) == 0x64A3FAF1u && !owner_masked(w, i)) return 1; return 0; }
static __inline u8 live3(Ts4RelArray *nodes, Owner *w, u32 i) { if (node_kind2(nodes, i) != 0x64A3FAF1u) return 0; return !owner_masked(w, i); }
static __inline u8 either(u8 a, u8 b) { return a || b; }
#define HEAD Owner *w = o->owner; Data *d = o->data; Ts4RelArray *nodes = &d->nodes; Pair *p = ent_pair2(d, w);

int f1(Obj2 *o) { HEAD u32 a = p->a, b = p->b; u8 fa = live(nodes, w, a); u8 fb = live(nodes, w, b); if (fa) return 1; if (fb) return 1; return 0; }
int f2(Obj2 *o) { HEAD u32 a = p->a, b = p->b; u8 fa = live(nodes, w, a); u8 fb = live(nodes, w, b); if (!fa && !fb) return 0; return 1; }
u8 f3(Obj2 *o) { HEAD u32 a = p->a, b = p->b; u8 fa = live(nodes, w, a); u8 fb = live(nodes, w, b); if (!fa && !fb) return 0; return 1; }
int f4(Obj2 *o) { HEAD u32 a = p->a, b = p->b; u8 fa = live(nodes, w, a); u8 fb = live(nodes, w, b); return (fa || fb) ? 1 : 0; }
int f5(Obj2 *o) { HEAD u32 a = p->a, b = p->b; u8 fb; u8 fa = live(nodes, w, a); fb = live(&d->nodes, w, b); if (fa || fb) return 1; return 0; }
int f6(Obj2 *o) { Owner *w = o->owner; Data *d = o->data; Pair *p = ent_pair2(d, w); u32 a = p->a, b = p->b; u8 fa = live(&d->nodes, w, a); u8 fb = live(&d->nodes, w, b); if (fa || fb) return 1; return 0; }
static __inline int any2(Ts4RelArray *nodes, Owner *w, u32 a, u32 b) { u8 fa = live(nodes, w, a); u8 fb = live(nodes, w, b); if (fa || fb) return 1; return 0; }
int f7(Obj2 *o) { HEAD return any2(nodes, w, p->a, p->b); }
static __inline int any3(Ts4RelArray *nodes, Owner *w, Pair *p) { u8 fa = live(nodes, w, p->a); u8 fb = live(nodes, w, p->b); if (fa || fb) return 1; return 0; }
int f8(Obj2 *o) { HEAD return any3(nodes, w, p); }
