/* 0x887D0A30: condition list test against a per-entry bit row (glue). */
typedef unsigned int u32;
typedef unsigned char u8;
struct OffArr { int off; u32 count; char *data() { return (char *)this + off; } };
struct GlueCondItem { u8 pad[0x10]; u8 set; u8 pad2[3]; };
struct GlueCond {
    u32 kind; u32 idx; u32 mask; u32 pad;
    GlueCondItem *first; GlueCondItem *last; GlueCondItem *end;
    bool all_set() const {
        for (GlueCondItem *i = first; i != last; ++i)
            if (!i->set) return false;
        return true;
    }
};
struct GlueCondEntry { u8 pad[0x8c]; };
struct GlueCondCtx { u8 pad0[0xc]; u32 stride; u8 pad1[0x40]; OffArr entries; u8 pad2[0x2c]; OffArr bits; };
struct GlueCondVec {
    GlueCond *first; GlueCond *last; GlueCond *end;
    u32 size() const { return last - first; }
    bool empty() const { return size() == 0; }
};
extern "C" bool ts4_glue_conds_test_887D0A30(GlueCondVec *self, GlueCondCtx *ctx, GlueCondEntry *e)
{
    bool r = false;
    if (e != 0) {
        int i = e - (GlueCondEntry *)ctx->entries.data();
        u32 *row = (u32 *)ctx->bits.data() + i * ctx->stride;
        if (self->empty()) r = true;
        for (GlueCond *c = self->first; c != self->last; ++c) {
            if (c->kind) {
                r = true;
                u32 v = row[c->idx];
                if (v == 0) {
                    if (!c->all_set()) return false;
                } else if ((c->mask & v) == 0) return false;
            }
        }
    }
    return r;
}
