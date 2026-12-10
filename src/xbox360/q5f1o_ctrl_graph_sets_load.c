/* Swing_DLL.xex 0x886BCC98 (ctrl): builds one 0xA0-byte graph node set per 0x18-byte record of the
 * self-relative table at self->fc + 0x30: allocates it, constructs it (ts4_obj44_pair_owner_ctor_88695E78), lets it load
 * its nodes from the record (ts4_shot_graph_nodes_load_886B7AF0, with the 12-byte bind struct by
 * value and the owner) and appends it to the vector at self + 0x10. Plain route.
 * The name stays fn_: ts4_owner_bind_source_slot_886BCDA8 calls it by that name. */
typedef unsigned int u32;
extern void *lbl_88D45B38;
struct Q5f1oBind { u32 first, second, third; };
struct Q5f1oRec { u32 w[6]; };
struct Q5f1oTable { int offset; int count; };
struct Q5f1oSet;
struct Q5f1oSetVec { struct Q5f1oSet **first, **last, **end; };
struct Q5f1oSelf {
    u32 f0, f4, f8;
    char *fc;
    struct Q5f1oSetVec sets;
};
void *ts4_node_dispatch_with_target_88613268(void *heap, int size, int align, int flags, int tag);
struct Q5f1oSet *ts4_obj44_pair_owner_ctor_88695E78(void *mem);
void ts4_shot_graph_nodes_load_886B7AF0(struct Q5f1oSet *self, struct Q5f1oRec *src, struct Q5f1oBind arg, void *owner);
void ts4_vector_grow_append_scalar4_88174A38(struct Q5f1oSetVec *v, struct Q5f1oSet **where, struct Q5f1oSet **value);

static __inline struct Q5f1oRec *q5f1o_begin(struct Q5f1oTable *a)
{
    struct Q5f1oRec *r = 0;
    if (a->offset != -1) r = (struct Q5f1oRec *)((char *)a + a->offset);
    return r;
}
static __inline struct Q5f1oRec *q5f1o_end(struct Q5f1oTable *a)
{
    struct Q5f1oRec *r = 0;
    if (a->offset != -1) r = (struct Q5f1oRec *)((char *)a + (a->count * 0x18 + a->offset));
    return r;
}
void fn_886BCC98(struct Q5f1oSelf *self, struct Q5f1oBind *bind, void *owner);
void fn_886BCC98(struct Q5f1oSelf *self, struct Q5f1oBind *bind, void *owner)
{
    struct Q5f1oTable *t = (struct Q5f1oTable *)(self->fc + 0x30);
    struct Q5f1oRec *e = q5f1o_begin(t);
    struct Q5f1oRec *end = q5f1o_end(t);
    for (; e != end; e++) {
        void *m = ts4_node_dispatch_with_target_88613268(lbl_88D45B38, 0xa0, 4, 0, 2);
        struct Q5f1oSet *n;
        struct Q5f1oSet *s;
        if (m != 0)
            n = ts4_obj44_pair_owner_ctor_88695E78(m);
        else
            n = 0;
        s = n;
        if (n != 0) {
            struct Q5f1oSetVec *v;
            ts4_shot_graph_nodes_load_886B7AF0(n, e, *bind, owner);
            v = &self->sets;
            if (v->last != v->end) {
                if (v->last != 0) *v->last = n;
                v->last++;
            } else {
                ts4_vector_grow_append_scalar4_88174A38(v, v->last, &s);
            }
        }
    }
}
