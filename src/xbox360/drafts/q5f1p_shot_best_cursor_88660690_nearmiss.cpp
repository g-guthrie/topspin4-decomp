/* nearmiss: 158 off, size 0x2a0 vs 0x2ac (perm not run); LTCG --flags /Oc with contexts
 * me_ts4_cursor_out_of_range_886603C0.c + pp1_pool_primer.c. Prologue shape is right only with a C++
 * by-value return (NRVO slot lets the first list load hoist above the result stores). Blocker: the
 * target does not CSE cursor.list between the inlined out-of-range test and the weight read (it
 * reloads +0x34 then +0x30, three words total), mine keeps list in r9. A by-value weight(Cursor)
 * gives the right test block (first diff +0x88) but copies through the stack. */
/* Swing_DLL.xex 0x88660690 (shot): pick the best of an owner's four ball-link cursors.
 * Returns (by value) the cursor whose current link item has the highest leading float; a cursor
 * that is out of range (ts4_cursor_out_of_range_886603C0, inlined by LTCG) is skipped. When none
 * qualifies the result is the empty cursor {-1, none, 0.0f, 0}.
 * LTCG route with the pool primer (the running maximum starts at the pooled -FLT_MAX).
 * Name kept as fn_: ts4_rx_resolve_886A4AE0 and others call it. */
typedef unsigned char u8;
struct Item8 { float weight; int b; };
struct Vec8 { Item8 *first; Item8 *last; };
struct List { u8 pad[0x7c]; Vec8 items; };

extern "C" const float g_ts4_event_value;   /* 0.0f */

struct Cursor {
    int index;
    List *list;
    float t;
    int id;
    Cursor() : index(-1), list(0), t(g_ts4_event_value), id(0) {}
    float weight() const { return list->items.first[index].weight; }
};
struct CursorOwner { u8 pad[0x30]; Cursor cursors[4]; };

extern "C" u8 ts4_cursor_out_of_range_886603C0(Cursor *c);

/* Swing_DLL.xex 0x88660690 */
extern "C" Cursor fn_88660690(CursorOwner *self)
{
    Cursor out;
    float best = -3.4028234663852886e+38f;
    if (!ts4_cursor_out_of_range_886603C0(&self->cursors[0]) && self->cursors[0].weight() > best) {
        best = self->cursors[0].weight();
        out = self->cursors[0];
    }
    if (!ts4_cursor_out_of_range_886603C0(&self->cursors[1]) && best < self->cursors[1].weight()) {
        best = self->cursors[1].weight();
        out = self->cursors[1];
    }
    if (!ts4_cursor_out_of_range_886603C0(&self->cursors[2]) && best < self->cursors[2].weight()) {
        best = self->cursors[2].weight();
        out = self->cursors[2];
    }
    if (!ts4_cursor_out_of_range_886603C0(&self->cursors[3]) && best < self->cursors[3].weight()) {
        best = self->cursors[3].weight();
        out = self->cursors[3];
    }
    return out;
}
