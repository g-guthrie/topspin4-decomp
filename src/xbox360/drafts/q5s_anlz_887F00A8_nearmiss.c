/* nearmiss: 27 off (0x887F00A8, plain /Oc); the addic. prologue now matches. Open: the target reloads the item table offset
 * for the end pointer (lwz r9,0(r11) after the begin branch) and iterates the key pointer in place (no mr r8,r10).
 * Tried: address-taken table/begin, out-param begin, two table reads, long/alias types, C++ member begin/end. */
typedef unsigned int u32;
typedef struct Rel { int off; int count; } Rel;
typedef struct Item { u32 a, b, key, c; u32 index; } Item;
typedef struct Obj { char pad[0xac]; Rel *tables[4]; } Obj;
static __inline Item *items_begin(Rel *r) { Item *p = 0; if (r->off != -1) p = (Item *)((char *)r + r->off); return p; }
static __inline Item *items_end(Rel *r) { Item *p = 0; if (r->off != -1) p = (Item *)((char *)r + (r->count * 20 + r->off)); return p; }
static __inline u32 *keys_begin(Rel *r) { u32 *p = 0; if (r->off != -1) p = (u32 *)((char *)r + r->off); return p; }
static __inline u32 *keys_end(Rel *r) { u32 *p = 0; if (r->off != -1) p = (u32 *)((char *)r + (r->count * 4 + r->off)); return p; }
void f(Obj *self, int which, Rel *keys)
{
    Rel **tables = self->tables;
    Rel *t;
    Item *b, *e, *it;
    u32 *k, *ke;
    u32 i;
    if (tables == 0) return;
    if (keys == 0) return;
    t = ((Rel **)self)[which + 0x2b];
    b = items_begin(t);
    e = items_end(t);
    k = keys_begin(keys);
    ke = keys_end(keys);
    for (i = 0; k != ke; k++, i++) {
        u32 key = *k;
        for (it = b; it != e; it++) {
            if (it->key == key) { it->index = i; break; }
        }
    }
}
