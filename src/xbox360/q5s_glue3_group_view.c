/* Swing_DLL.xex glue 0x8883D1B8: return the last 0x1C-byte item of the current item list: the doc's own list,
 * or (when grouped and not locked) the first selected group's list / the first group's list. 0 when empty.
 * The group table header is read through volatile helpers in the loop (target reloads `off`). */
#ifndef _MSC_VER
#define __forceinline inline
#endif
typedef unsigned int u32;
typedef unsigned char u8;
struct GlueItem1C { u32 w[7]; };
struct GlueItemList { int off; u32 pad4[2]; u32 count; };
struct GlueGroup28 {
    char pad00[0xc];
    struct GlueItemList items; /* +0x0C */
    char pad1c[0x24 - 0x1c];
    u8 selected;               /* +0x24 */
    char pad25[3];
};
struct GlueGroupArr { int off; u32 count; };
struct GlueGroupDoc {
    char pad00[0xc];
    struct GlueGroupArr groups; /* +0x0C */
    char pad14[0x18 - 0x14];
    u8 locked;                  /* +0x18 */
    u8 pad19;
    u8 grouped;                 /* +0x1A */
    u8 pad1b;
    struct GlueItemList items;  /* +0x1C */
};
struct GlueGroupView { char pad[0x1c]; struct GlueGroupDoc *doc; };

static __forceinline struct GlueGroup28 *grp_end(volatile struct GlueGroupArr *a)
{
    struct GlueGroup28 *r = 0;
    int off = a->off;
    if (off != -1) r = (struct GlueGroup28 *)((char *)a + (a->count * 0x28 + off));
    return r;
}
static __forceinline struct GlueGroup28 *grp_begin(volatile struct GlueGroupArr *a)
{
    struct GlueGroup28 *r = 0;
    int off = a->off;
    if (off != -1) r = (struct GlueGroup28 *)((char *)a + off);
    return r;
}

static __forceinline struct GlueGroup28 *grp_begin_nv(struct GlueGroupArr *a)
{
    struct GlueGroup28 *r = 0;
    if (a->off != -1) r = (struct GlueGroup28 *)((char *)a + a->off);
    return r;
}
static __forceinline struct GlueItem1C *item_last(volatile struct GlueItemList *l)
{
    struct GlueItem1C *r = 0;
    int off = l->off;
    if (off != -1)
        r = (struct GlueItem1C *)((char *)l + (l->count * 0x1c + off)) - 1;
    return r;
}

struct GlueItem1C *ts4_glue_view_last_item_8883D1B8(struct GlueGroupView *self, u8 selected_only)
{
    struct GlueGroupDoc *d = self->doc;
    struct GlueItemList *l;
    if (d->grouped == 1 && d->locked != 1) {
        struct GlueGroup28 *g;
        if (selected_only == 1) {
            volatile struct GlueGroupArr *a = &d->groups;
            struct GlueGroup28 *e = grp_end(a);
            for (g = grp_begin(a); g != e; g++) {
                if (g->selected == 1)
                    goto found;
            }
            return 0;
        } else {
            g = grp_begin_nv(&d->groups);
        }
    found:
        l = &g->items;
    } else {
        l = &d->items;
    }
    return item_last(l);
}
