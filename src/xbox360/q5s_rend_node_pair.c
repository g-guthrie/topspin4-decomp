/* Renderer: tests on the two graph nodes an object's entry links to (self-relative XData tables). LTCG route, /Oc. */
#include "include/ts4/containers.h"
typedef unsigned int u32;

#define TS4_REND_NODE_KIND_64A3FAF1 0x64A3FAF1u

typedef struct Ts4RendGraphNode {
    char pad_0000[0x18];
    u32 kind;               /* +0x18 V 886FACC8: name hash of the node kind */
    char pad_001c[4];
} Ts4RendGraphNode;         /* 0x20 V 886FACC8 (index scale) */

typedef struct Ts4RendNodePair { int a, b; } Ts4RendNodePair;   /* V 886FACC8: two node indices */

typedef struct Ts4RendGraphEntry {
    int pair_rel;           /* +0x00 V 886FACC8: self-relative offset of a Ts4RendNodePair */
    char pad_0004[0xC];
} Ts4RendGraphEntry;        /* 0x10 V 886FACC8 (index scale) */

typedef struct Ts4RendGraphData {
    char pad_0000[0x44];
    Ts4RelArray nodes;      /* +0x44 V 886FACC8: Ts4RendGraphNode[] */
    char pad_004c[4];
    Ts4RelArray entries;    /* +0x50 V 886FACC8: Ts4RendGraphEntry[] */
} Ts4RendGraphData;

typedef struct Ts4RendGraphOwner {
    char pad_0000[0x220];
    int entry_index;        /* +0x220 V 886FACC8: 1-based, counted back from the table start */
} Ts4RendGraphOwner;

typedef struct Ts4RendGraphUser {
    char pad_0000[0x94];
    Ts4RendGraphOwner *owner;   /* +0x94 V 886FACC8 */
    Ts4RendGraphData *data;     /* +0x98 V 886FACC8 */
} Ts4RendGraphUser;

/* The address helper keeps the table header address in a register (addi) the way the original does. */
static __inline char *ts4_rend_rel_base(Ts4RelArray *a) { return (char *)a + a->offset; }
static __inline u32 ts4_rend_graph_node_kind(Ts4RendGraphUser *o, int i)
{
    return ((Ts4RendGraphNode *)ts4_rend_rel_base(&o->data->nodes) + i)->kind;
}
static __inline Ts4RendNodePair *ts4_rend_graph_pair(Ts4RendGraphUser *o)
{
    Ts4RendGraphEntry *e = (Ts4RendGraphEntry *)ts4_rend_rel_base(&o->data->entries) - o->owner->entry_index;
    return (Ts4RendNodePair *)ts4_rend_rel_base((Ts4RelArray *)&e[1].pair_rel);
}

/* 0x886FACC8: 1 when either node of the object's pair has kind 0x64A3FAF1. */
int ts4_rend_graph_pair_has_kind_886FACC8(Ts4RendGraphUser *o)
{
    Ts4RendNodePair *p = ts4_rend_graph_pair(o);
    u32 h = TS4_REND_NODE_KIND_64A3FAF1;
    if (ts4_rend_graph_node_kind(o, p->a) == h || ts4_rend_graph_node_kind(o, p->b) == h)
        return 1;
    return 0;
}
