/* Renderer nodes (class of ts4_node_open / fn_886F5FB0): open, then bind the active resource.
 * LTCG route, /Oc. */
typedef unsigned int u32;

/* 12-byte reference passed by value (two registers: r4 and the high half of r5). */
typedef struct Ts4RendRef { u32 a, b, c; } Ts4RendRef;

typedef struct Ts4RendNode Ts4RendNode;
typedef struct Ts4RendRes Ts4RendRes;
typedef struct Ts4RendResVt {
    void *slot_00[3];
    void (*bind)(Ts4RendRes *res, Ts4RendRef ref);      /* +0x0C V 886FC238 */
} Ts4RendResVt;
struct Ts4RendRes { Ts4RendResVt *vt; };
typedef struct Ts4RendNodeVt {
    void *slot_00[17];
    Ts4RendRef (*get_ref)(Ts4RendNode *node);           /* +0x44 V 886FC238 */
} Ts4RendNodeVt;
struct Ts4RendNode {
    Ts4RendNodeVt *vt;
    char pad_0004[0x30];
    Ts4RendRes *active;     /* +0x34 V 886F5FB0 (set by open) 886FC238 */
};

extern void *fn_886F5FB0(Ts4RendNode *node, u32 *key, u32 id);  /* node open (me_ts4_node_open_886F5FB0.c) */

/* 0x886FC238: open the node; when that produced a resource, hand it the node's own reference. */
void *ts4_rend_node_open_bind_886FC238(Ts4RendNode *node, u32 *key, u32 id)
{
    void *r = fn_886F5FB0(node, key, id);
    if (r) {
        Ts4RendRes *res = node->active;
        res->vt->bind(res, node->vt->get_ref(node));
    }
    return r;
}
