/*
 * q5s anlz: fire the links of one output of one node (Swing_DLL.xex 0x887F8B80).
 * self+0x5C is a table of per-node vectors of per-output link lists; a link is {target node (1-based), event}.
 * A link with a target calls slot 7 of the target node object (+0x2C table) with the event and queues the node
 * in the pending list of its layer (+0x44 gives the layer index, +0x50 the per-layer vectors). A link without a
 * target sends the event for target +0x8 through slot 13 of the sink at +0x24.
 */
typedef unsigned int u32;

extern "C" void ts4_vector_realloc_insert_88263908(void *vec, void *where, void *item, int count, int flag);

struct Q5sAnlzFl_NodeObj {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06();
    virtual void on_event(u32 ev); /* +0x1C */
};
struct Q5sAnlzFl_Sink {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12();
    virtual void send(u32 target, u32 ev); /* +0x34 */
};

struct Q5sAnlzFl_Link { u32 node; u32 ev; };
struct Q5sAnlzFl_LinkVec { Q5sAnlzFl_Link *first; Q5sAnlzFl_Link *last; Q5sAnlzFl_Link *cap; };
struct Q5sAnlzFl_OutVec { Q5sAnlzFl_LinkVec *first; Q5sAnlzFl_LinkVec *last; Q5sAnlzFl_LinkVec *cap; };

struct Q5sAnlzFl_PendVec {
    Q5sAnlzFl_NodeObj **first;
    Q5sAnlzFl_NodeObj **last;
    Q5sAnlzFl_NodeObj **cap;

    void push_back(Q5sAnlzFl_NodeObj *const &v)
    {
        if (last != cap) {
            Q5sAnlzFl_NodeObj **p = last;
            if (p)
                *p = v;
            ++last;
        } else
            ts4_vector_realloc_insert_88263908(this, last, (void *)&v, 1, 1);
    }
};

struct Q5sAnlzFl_Self {
    void *vt;
    u32 k4;
    u32 target;                    /* +0x08 */
    char pad0c[0x18];
    Q5sAnlzFl_Sink *sink;          /* +0x24 */
    char pad28[4];
    Q5sAnlzFl_NodeObj **nodes;     /* +0x2C */
    char pad30[0x14];
    int *layers;                   /* +0x44 */
    char pad48[8];
    Q5sAnlzFl_PendVec *pending;    /* +0x50 */
    char pad54[8];
    Q5sAnlzFl_OutVec *outputs;     /* +0x5C */
};

/* 0x887F8B80 */
extern "C" void ts4_anlz_fire_links_887F8B80(Q5sAnlzFl_Self *self, int node, int output)
{
    if (output == -1)
        return;
    Q5sAnlzFl_LinkVec *links = &self->outputs[node].first[output];
    Q5sAnlzFl_Link *end = links->last;
    Q5sAnlzFl_Link *it = links->first;
    if (end != it) {
        do {
            u32 n = it->node;
            u32 ev = it->ev;
            if (n != 0) {
                Q5sAnlzFl_NodeObj *obj = self->nodes[n - 1];
                int layer = self->layers[n - 1];
                obj->on_event(ev);
                self->pending[layer].push_back(obj);
            } else {
                Q5sAnlzFl_Sink *s = self->sink;
                if (s)
                    s->send(self->target, ev);
            }
            it++;
        } while (it != end);
    }
}
