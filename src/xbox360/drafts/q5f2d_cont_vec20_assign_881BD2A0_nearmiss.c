/* nearmiss: 69 off (perm best 69 after 252 candidates); 0x881BD2A0 vector<20-byte item>::operator=. Blockers: dest-begin register r10 vs target r8 at entry; second copy loop indexes (stwx) on the first field with an extra subi r8,r8,8 in the target, mine indexes on the third field. */
#ifndef _MSC_VER
#define __forceinline inline
#endif
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Item { int a, b, c, d; u8 e; } Item;
typedef struct Vec { Item *first; Item *last; Item *end; } Vec;
extern Item *ts4_if_call_seq_u32_lbl_88D45B38_8817F480(Item **allocator, u32 count);
extern void ts4_destroy_owned_object(void *p);
static __forceinline void item_assign(Item *d, const Item *s) { d->a = s->a; d->b = s->b; d->c = s->c; d->d = s->d; d->e = s->e; }
static __forceinline Item *copy_items(Item *first, Item *last, Item *result)
{
    int n;
    for (n = last - first; n > 0; --n) {
        item_assign(result, first);
        ++first;
        ++result;
    }
    return result;
}
Vec *f(Vec *self, const Vec *src)
{
    if (src != self) {
        Item *sb = src->first;
        Item *db = self->first;
        Item *se = src->last;
        u32 n = se - src->first;
        if (n > (u32)(self->end - db)) {
            Item *p;
            Item *it;
            if (n != 0)
                p = ts4_if_call_seq_u32_lbl_88D45B38_8817F480(&self->end, n);
            else
                p = 0;
            for (it = sb; it != se; it++) {
                Item *d = (Item *)((char *)p + ((char *)it - (char *)sb));
                if (d != 0)
                    *d = *it;
            }
            ts4_destroy_owned_object(self->first);
            self->first = p;
            self->end = p + n;
        } else {
            u32 size = self->last - db;
            if (size >= n) {
                copy_items(sb, src->last, self->first);
            } else {
                Item *d;
                Item *s;
                Item *e;
                copy_items(sb, src->first + size, db);
                d = self->last;
                s = src->first + (self->last - self->first);
                e = src->last;
                for (; s != e; s++, d++) {
                    if (d != 0)
                        *d = *s;
                }
            }
        }
        self->last = self->first + n;
    }
    return self;
}
