/* Swing_DLL.xex glue 0x8883CC80: search the 0x104-byte entries of every source table (vslot +0x4C)
 * for the entry whose id (+0xE0) matches; 0 if none. */
typedef unsigned int u32;
#ifndef _MSC_VER
#define __forceinline inline
#endif
struct GlueEntry104 { char pad00[0xe0]; int id; char pade4[0x104 - 0xe4]; };
struct GlueEntryTable {
    int off; u32 count;
};
static __forceinline GlueEntry104 *tbl_end(GlueEntryTable *t)
{
    GlueEntry104 *r = 0;
    if (t->off != -1) r = (GlueEntry104 *)((char *)t + (t->count * 0x104 + t->off));
    return r;
}
static __forceinline GlueEntry104 *tbl_begin(GlueEntryTable *t)
{
    GlueEntry104 *r = 0;
    if (t->off != -1) r = (GlueEntry104 *)((char *)t + t->off);
    return r;
}
struct GlueSource {
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04(); virtual void s05(); virtual void s06(); virtual void s07();
    virtual void s08(); virtual void s09(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14d(); virtual void s15();
    virtual void s16(); virtual void s17(); virtual void s18();
    virtual GlueEntryTable *table(int which); /* +0x4C */
};
struct GlueSourceSlot { GlueSource *src; u32 pad[3]; };
struct GlueSourceArr { GlueSourceSlot *items; };
struct GlueSourceList { u32 pad0; GlueSourceArr *arr; u32 count; };
struct GlueEntryOwner { char pad[0x50]; GlueSourceList *sources; };

static __forceinline GlueSource *src_at(GlueSourceList *l, u32 i)
{
    GlueSource *r = 0;
    if (i < l->count) r = l->arr->items[i].src;
    return r;
}

extern "C" GlueEntry104 *ts4_glue_find_entry_by_id_8883CC80(GlueEntryOwner *self, int id)
{
    u32 i = 0;
    u32 n = self->sources->count;
    if (n != 0) {
        do {
            GlueEntryTable *t = src_at(self->sources, i)->table(0);
            GlueEntry104 *e = tbl_end(t);
            GlueEntry104 *it;
            for (it = tbl_begin(t); it != e; it++) {
                if (it->id == id) return it;
            }
            i++;
        } while (i < n);
    }
    return 0;
}
