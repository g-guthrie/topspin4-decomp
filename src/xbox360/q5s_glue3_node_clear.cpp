/* 889272B8: destroys every node entry of the owner vector (all, or all but the first when keep_first is set), erases them and sets active = keep_first != 0. */
typedef unsigned int u32;
struct GlueNode {
    virtual void v00(int del);
    virtual void v04(); virtual void v08(); virtual void v0c(); virtual void v10();
    virtual void reset();
    char pad[0x4c];
    u32 f50;
};
struct GlueNodeEntry { GlueNode *node; u32 a, b, c; };
struct GlueNodeVec { GlueNodeEntry *begin, *end; };
struct GlueNodeOwner { u32 f0; GlueNodeVec *vec; u32 active; u32 keep_first; };

extern "C" void ts4_glue_nodes_clear_889272B8(GlueNodeOwner *self)
{
    GlueNodeVec *v = self->vec;
    GlueNodeEntry *first = self->keep_first ? v->begin + 1 : v->begin;
    GlueNodeEntry *last = v->end;
    GlueNodeEntry *it = first;
    if (first != last) {
        do {
            GlueNode *n = it->node;
            n->f50 = 0;
            n->reset();
            n->v00(1);
        } while (++it != last);
    }
    if (first != it) {
        GlueNodeEntry *src = v->end;
        GlueNodeEntry *dst = first;
        for (int cnt = (int)(v->end - src); cnt > 0; --cnt) {
            *dst = *src;
            ++dst; ++src;
        }
        v->end = dst;
    }
    self->active = self->keep_first != 0;
}
