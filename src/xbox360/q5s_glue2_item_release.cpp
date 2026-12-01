/* q5s_glue2_item_release.cpp - release owned items (Top Spin 4, Xbox 360).
 * 0x88941780: disables lbl_88D4589C->enabled, calls release(0) (vtable slot 19)
 * on each non-null item of the vector at +0x220, clears it, re-enables.
 * Verified: fn_check_ltcg MATCH, MSVC 16.00.10224 /Oc LTCG. */
extern "C" {
void *fn_88562DC0(void *dst, const void *src, unsigned int n); /* memmove */
}
struct TS4GlueFlags88D4589C {
    unsigned char pad0[0x42];
    unsigned char enabled; /* +0x42 */
};
extern "C" TS4GlueFlags88D4589C *lbl_88D4589C;

struct TS4GlueItem88941780 {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18();
    virtual void release(int flags); /* slot 19, +0x4C */
};
typedef TS4GlueItem88941780 *TS4GlueItemPtr;

static inline TS4GlueItemPtr *ts4_glue_ucopy(TS4GlueItemPtr *first, TS4GlueItemPtr *last, TS4GlueItemPtr *dest)
{
    unsigned int off;
    if (last == first)
        return dest;
    off = (char *)last - (char *)first;
    return (TS4GlueItemPtr *)((char *)fn_88562DC0(dest, first, off) + off);
}

struct TS4GlueItemVec {
    TS4GlueItemPtr *first;
    TS4GlueItemPtr *last;
    TS4GlueItemPtr *end;
    void clear() { last = ts4_glue_ucopy(last, last, first); }
};

struct TS4GlueOwner88941780 {
    unsigned char pad0[0x220];
    TS4GlueItemVec items; /* +0x220 */
};

/* Release every item (slot 19 with 0) and clear the list, with the global enable flag off meanwhile. */
extern "C" void ts4_glue_release_items_88941780(TS4GlueOwner88941780 *self)
{
    TS4GlueItemPtr *it;
    lbl_88D4589C->enabled = 0;
    for (it = self->items.first; it != self->items.last; ++it) {
        if (*it)
            (*it)->release(0);
    }
    self->items.clear();
    lbl_88D4589C->enabled = 1;
}
