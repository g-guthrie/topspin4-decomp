/* Swing_DLL.xex 0x887D07D8: resolves a list of binding entries against the object's table (self+0x44).
 * For each entry with items: finds the table group whose key equals the entry key (self-relative array at
 * table+8, stride 0x10), stores the group pointer and its index; then for each item finds the group's u32
 * slot equal to the item key, stores slot pointer, slot index and bit (1 << index) and ORs the bit into the
 * entry mask. Returns 1 when the list is empty or any item was resolved, 0 when there is no table.
 * The entry iterator is address-taken (promoted late), so the item range is re-read after the group store. */
typedef unsigned int u32;
typedef struct Q5sGlueBind_Rel { int offset; int count; } Q5sGlueBind_Rel;
typedef struct Q5sGlueBind_Group { Q5sGlueBind_Rel items; u32 f8; u32 key; } Q5sGlueBind_Group;
typedef struct Q5sGlueBind_Table { u32 f0, f4; Q5sGlueBind_Rel groups; } Q5sGlueBind_Table;
typedef struct Q5sGlueBind_Item { u32 *slot; u32 key; int index; u32 bit; u32 f10; } Q5sGlueBind_Item;
typedef struct Q5sGlueBind_Entry {
    Q5sGlueBind_Group *group; int index; u32 mask; u32 key;
    Q5sGlueBind_Item *first, *last, *cap;
} Q5sGlueBind_Entry;
typedef struct Q5sGlueBind_Vec { Q5sGlueBind_Entry *first, *last; } Q5sGlueBind_Vec;
typedef struct Q5sGlueBind_Self { char pad[0x44]; Q5sGlueBind_Table *table; } Q5sGlueBind_Self;

int ts4_glue_bind_entries_887D07D8(Q5sGlueBind_Self *self, Q5sGlueBind_Vec *v)
{
    int res = 0;
    Q5sGlueBind_Entry *e, *elast; Q5sGlueBind_Entry **pe = &e;
    Q5sGlueBind_Item *it, *ilast;
    if (self->table != 0) {
        elast = v->last;
        if (elast - v->first == 0) res = 1;
        for (*pe = v->first; e != elast; e++) {
            Q5sGlueBind_Rel *g;
            Q5sGlueBind_Group *found; Q5sGlueBind_Entry *ent;
            int i;
            if (e->last - e->first == 0) continue;
            g = &self->table->groups;
            found = 0;
            for (i = 0; i < g->count; i++) {
                Q5sGlueBind_Group *c = (Q5sGlueBind_Group *)((char *)g + g->offset) + i;
                if (c->key == e->key) { found = c; break; }
            }
            e->group = found;
            if (found == 0) continue;
            g = &self->table->groups;
            ent = e;
            ent->index = (int)(found - (Q5sGlueBind_Group *)((char *)g + g->offset));
            for (it = ent->first, ilast = ent->last; it != ilast; it++) {
                Q5sGlueBind_Rel *r = &ent->group->items;
                u32 *slot = 0;
                for (i = 0; i < r->count; i++) {
                    u32 *c = (u32 *)((char *)r + r->offset) + i;
                    if (*c == it->key) { slot = c; break; }
                }
                it->slot = slot;
                if (slot != 0) {
                    r = &ent->group->items;
                    it->index = (int)(slot - (u32 *)((char *)r + r->offset));
                    it->bit = 1u << it->index;
                    ent->mask |= it->bit;
                    res = 1;
                }
            }
        }
    }
    return res;
}
