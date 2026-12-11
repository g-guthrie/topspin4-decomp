/* Swing_DLL.xex 0x886B7AF0 (virtual of the class whose nodes use vtable lbl_880F4E2C): loads a node list.
 * Copies two header words of the serialized block `src` (+0x0C, +0x14), walks its self-relative entry array
 * and, for each entry of kind 0x78DB636D, allocates a 0x4C-byte node (vtable lbl_880F4E2C + one analyser,
 * vtable lbl_880D7600), lets the node load itself (virtual slot 1) and appends it to self's node vector.
 * Then binds the two analysers at +0x18 / +0x5C to the owner's graphs named src+0x10 and (when non-zero)
 * src+0x14. Plain route, /Oc.
 * The (r5, r6-high) argument is one 12-byte struct passed by value and forwarded to the node: that gives the
 * target's `std r6,home; lwz r24,home; rldicr r6,r24,32,31` (a separate pointer + one-word struct gives `mr`).
 */
typedef unsigned int u32;
extern char lbl_880D7600[];
extern char lbl_880F4E2C[];
extern void *lbl_88D45B38;

typedef struct Q5f1eVec { u32 *b, *e, *c; } Q5f1eVec;
typedef struct Q5f1eVec3 { Q5f1eVec v0, v1, v2; } Q5f1eVec3;
typedef struct Q5f1eAnalyser {     /* 0x44 bytes, vtable lbl_880D7600 */
    void *vt;
    u32 w04, w08, w0c, w10;
    Q5f1eVec3 m;   /* +0x14 */
    Q5f1eVec x;    /* +0x38 */
} Q5f1eAnalyser;
struct Q5f1eArg { u32 first, second, third; };   /* 12 bytes by value: r5 + high half of r6 */
struct Q5f1eEntry { u32 w0; u32 kind; };   /* 8 bytes */
struct Q5f1eNode;
struct Q5f1eOwner;
struct Q5f1eNodeVt {
    void *slot0;
    void (*load)(struct Q5f1eNode *self, struct Q5f1eEntry *e, struct Q5f1eArg arg, struct Q5f1eOwner *owner);
};
struct Q5f1eNode { struct Q5f1eNodeVt *vt; Q5f1eAnalyser sub; };
struct Q5f1eNodeVec { struct Q5f1eNode **first, **last, **end; };
struct Q5f1eSrc {
    int offset;         /* +0x00 self-relative entry array, -1 when absent */
    int count;          /* +0x04 */
    u32 w08;
    u32 w0c;            /* +0x0C */
    u32 graph_a;        /* +0x10 */
    u32 graph_b;        /* +0x14 */
};
struct Q5f1eGraphSet { unsigned char pad_00[0x8C]; unsigned char inputs_8c[0x48]; unsigned char outputs_d4[4]; };
struct Q5f1eOwner {
    unsigned char pad_000[0x44];
    struct Q5f1eGraphSet *graphs;      /* +0x44 */
    unsigned char pad_048[0x2E8];
    unsigned char inputs_330[4];       /* +0x330 */
};
struct Q5f1eSelf {
    void *vt;
    struct Q5f1eNodeVec nodes;   /* +0x04 */
    u32 w10;                     /* +0x10 */
    u32 w14;                     /* +0x14 */
    Q5f1eAnalyser a;             /* +0x18 */
    Q5f1eAnalyser b;             /* +0x5C */
};

void *ts4_node_dispatch_with_target_88613268(void *heap, int size, int align, int flags, int tag);
void ts4_vector_grow_append_scalar4_88174A38(struct Q5f1eNodeVec *v, struct Q5f1eNode **where, struct Q5f1eNode **value);
void *ts4_graph_set_find_8866F028(struct Q5f1eGraphSet *set, const u32 *name);
void fn_88911668(Q5f1eAnalyser *analyser, void *inputs, void *graph, void *graph_inputs, void *graph_outputs);

static __inline void q5f1e_vec_init(Q5f1eVec *v) { v->b = 0; v->e = 0; v->c = 0; }
static __inline void q5f1e_vec3_init(Q5f1eVec3 *m) { q5f1e_vec_init(&m->v0); q5f1e_vec_init(&m->v1); q5f1e_vec_init(&m->v2); }
static __inline void q5f1e_analyser_init(Q5f1eAnalyser *s)
{
    s->vt = lbl_880D7600;
    q5f1e_vec3_init(&s->m);
    q5f1e_vec_init(&s->x);
    s->w04 = 0; s->w08 = 0; s->w0c = 0; s->w10 = 0;
}
static __inline struct Q5f1eNode *q5f1e_node_ctor(struct Q5f1eNode *o)
{
    o->vt = (struct Q5f1eNodeVt *)lbl_880F4E2C;
    q5f1e_analyser_init(&o->sub);
    return o;
}
static __inline struct Q5f1eEntry *q5f1e_end(struct Q5f1eSrc *a)
{
    struct Q5f1eEntry *r = 0;
    if (a->offset != -1) r = (struct Q5f1eEntry *)((char *)a + (a->count * 8 + a->offset));
    return r;
}
static __inline struct Q5f1eEntry *q5f1e_begin(struct Q5f1eSrc *a)
{
    struct Q5f1eEntry *r = 0;
    if (a->offset != -1) r = (struct Q5f1eEntry *)((char *)a + a->offset);
    return r;
}

void ts4_shot_graph_nodes_load_886B7AF0(struct Q5f1eSelf *self, struct Q5f1eSrc *src, struct Q5f1eArg arg,
                                        struct Q5f1eOwner *owner)
{
    struct Q5f1eEntry *end, *e;
    struct Q5f1eGraphSet *graphs;
    void *g;
    self->w10 = src->w0c;
    self->w14 = src->graph_b;
    end = q5f1e_end(src);
    for (e = q5f1e_begin(src); e != end; e++) {
        if (e->kind == 0x78DB636Du) {
            void *m = ts4_node_dispatch_with_target_88613268(lbl_88D45B38, 0x4c, 4, 0, 2);
            struct Q5f1eNode *n;
            struct Q5f1eNode *t;
            if (m != 0)
                n = q5f1e_node_ctor((struct Q5f1eNode *)m);
            else
                n = 0;
            t = n;
            if (n != 0) {
                struct Q5f1eNodeVec *v;
                n->vt->load(n, e, arg, owner);
                v = &self->nodes;
                if (v->last != v->end) {
                    if (v->last != 0) *v->last = n;
                    v->last++;
                } else {
                    ts4_vector_grow_append_scalar4_88174A38(v, v->last, &t);
                }
            }
        }
    }
    {
        u32 name = src->graph_a;
        graphs = owner->graphs;
        g = ts4_graph_set_find_8866F028(graphs, &name);
        if (g)
            fn_88911668(&self->a, owner->inputs_330, g, graphs->inputs_8c, graphs->outputs_d4);
    }
    if (src->graph_b != 0) {
        g = ts4_graph_set_find_8866F028(graphs, &src->graph_b);
        if (g)
            fn_88911668(&self->b, owner->inputs_330, g, graphs->inputs_8c, graphs->outputs_d4);
    }
}
