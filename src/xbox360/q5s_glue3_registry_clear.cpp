/* 889461A8: registry shutdown. Calls slot 0x4C (arg 0) on every mapped object,
 * then deletes each one (slot 0, arg 1), clears the map (STLport clear) and
 * sets the cleared flag at +0x42. Load the node value into a local before the
 * null test, or cl emits a clrrwi copy for this. */
typedef unsigned int u32;
typedef unsigned char u8;
struct GlueRbNode { u32 color; GlueRbNode *parent, *left, *right; u32 key; struct GlueMapObj *value; };
struct GlueMapObj {
    virtual void destroy(int del);
    virtual void v04(); virtual void v08(); virtual void v0c(); virtual void v10(); virtual void v14();
    virtual void v18(); virtual void v1c(); virtual void v20(); virtual void v24(); virtual void v28();
    virtual void v2c(); virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3c();
    virtual void v40(); virtual void v44(); virtual void v48();
    virtual void shutdown(int arg);
};
struct GlueObjMap;
extern "C" void ts4_loop_call_seq_u32_offc_8817F860(GlueObjMap *m, GlueRbNode *n); /* erases a subtree */
struct GlueObjMap {
    GlueRbNode *header;
    u32 count;
    GlueRbNode *begin() const { return header->left; }
    GlueRbNode *end() const { return header; }
    void clear() {
        if (count != 0) {
            ts4_loop_call_seq_u32_offc_8817F860(this, header->parent);
            header->left = header;
            header->parent = 0;
            header->right = header;
            count = 0;
        }
    }
};
extern "C" GlueRbNode *ts4_rb_tree_increment_8815D480(GlueRbNode *n);
struct GlueObjRegistry { char pad[0x42]; u8 cleared; u8 pad43; GlueObjMap objs; };

extern "C" void ts4_glue_registry_clear_889461A8(GlueObjRegistry *self)
{
    self->cleared = 0;
    for (GlueRbNode *n = self->objs.begin(); n != self->objs.end(); n = ts4_rb_tree_increment_8815D480(n)) {
        GlueMapObj *o = n->value;
        if (o != 0)
            o->shutdown(0);
    }
    for (GlueRbNode *n = self->objs.begin(); n != self->objs.end(); n = ts4_rb_tree_increment_8815D480(n)) {
        GlueMapObj *o = n->value;
        if (o != 0)
            o->destroy(1);
    }
    self->objs.clear();
    self->cleared = 1;
}
