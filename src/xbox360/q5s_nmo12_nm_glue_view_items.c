/* nmo12 2026-12-02: glue view item helpers (Swing_DLL.xex 0x88841D10, 0x88841DA8), both built on
 * ts4_glue_view_last_item_8883D1B8 (src/xbox360/q5s_glue3_group_view.c).
 *   0x88841D10: take the last item of the selected list; its first word is a self-relative offset to a
 *               {off, count} table of 0x48-byte entries; return the first entry whose +0x2C flag is set, else 0.
 *   0x88841DA8: copy the +0x14 word of the last item of the current list into *out and return out.
 * Route: LTCG "/Oc /Ob1" with the callee's source as context (without /Ob1 the callee is inlined; without
 * both callers in the link the selected_only constant is propagated into the callee).
 * The self-relative resolves are inline helpers with a local result (open-coded, the table pointer's zero is
 * hoisted above the call), and the search keeps its result in a local set to 0 before the call. */
#ifndef _MSC_VER
#define __forceinline inline
#endif
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo12GlArr { int off; u32 count; } Q5sNmo12GlArr;
typedef struct Q5sNmo12GlEnt { u8 pad[0x2c]; u8 active; u8 pad2d[0x48 - 0x2d]; } Q5sNmo12GlEnt;
typedef struct Q5sNmo12GlItem { int arr_off; u32 w1[4]; u32 id; u32 w6; } Q5sNmo12GlItem;
typedef struct Q5sNmo12GlRef { u32 id; } Q5sNmo12GlRef;
extern Q5sNmo12GlItem *ts4_glue_view_last_item_8883D1B8(void *view, u8 selected_only);

static __forceinline Q5sNmo12GlArr *q5s_nmo12_gl_arr(Q5sNmo12GlItem *it)
{
    Q5sNmo12GlArr *r = 0;
    if (it->arr_off != -1) r = (Q5sNmo12GlArr *)((char *)it + it->arr_off);
    return r;
}

static __forceinline Q5sNmo12GlEnt *q5s_nmo12_gl_end(Q5sNmo12GlArr *a)
{
    Q5sNmo12GlEnt *r = 0;
    if (a->off != -1) r = (Q5sNmo12GlEnt *)((char *)a + (a->count * 0x48 + a->off));
    return r;
}

static __forceinline Q5sNmo12GlEnt *q5s_nmo12_gl_begin(Q5sNmo12GlArr *a)
{
    Q5sNmo12GlEnt *r = 0;
    if (a->off != -1) r = (Q5sNmo12GlEnt *)((char *)a + a->off);
    return r;
}

Q5sNmo12GlEnt *ts4_glue_view_first_active_88841D10(void *view)
{
    Q5sNmo12GlEnt *r = 0;
    Q5sNmo12GlArr *a = q5s_nmo12_gl_arr(ts4_glue_view_last_item_8883D1B8(view, 1));
    Q5sNmo12GlEnt *end = q5s_nmo12_gl_end(a);
    Q5sNmo12GlEnt *e;
    for (e = q5s_nmo12_gl_begin(a); e != end; e++) {
        if (e->active) {
            r = e;
            break;
        }
    }
    return r;
}

Q5sNmo12GlRef *ts4_glue_view_last_ref_88841DA8(Q5sNmo12GlRef *out, void *view)
{
    out->id = ts4_glue_view_last_item_8883D1B8(view, 0)->id;
    return out;
}
