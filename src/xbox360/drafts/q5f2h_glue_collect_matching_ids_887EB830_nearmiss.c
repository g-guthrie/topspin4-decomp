/* nearmiss: 40 off (no perm run; block layout only); 0x887EB830 collect matching item ids: for each 0x14-byte item of self (+0x30) with an id, a def not flagged (+0x10 != 1), matching opts (a/b unless any_a/any_b) and matching every {key,value} condition (key 0xD7195E46 compares the item group, other keys search the def pair range), replace the same-group entry of out when its def rank is higher, else push the id. Blocker: target keeps the key==0xD7195E46 arm and the ++c latch inside the condition loop (search arm ends `beq exit; b latch`), ours moves that arm and the latch behind the dedupe loop (search arm ends `bne latch`, exit check falls through). Same 40 for for/while/do-while, continue forms, helper inlines returning the cursor or c==ce, if (c == ce) {...}; the key==K-first order gives 59; a bool predicate gives 0x22c. Plain and LTCG /Oc agree. */
#ifndef _MSC_VER
#define __forceinline inline
#endif
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Pair { u32 key, value; } Pair;
typedef struct Def { u32 w0, w4, w8, wc; u8 b10; char p11[3]; Pair *pairs; } Def;
typedef struct Item { u32 id, group; Def *def; u32 first, last; } Item;
typedef struct ItemVec { Item *first, *last, *end; } ItemVec;
typedef struct PairVec { Pair *first, *last, *end; } PairVec;
typedef struct U32Vec { u32 *first, *last, *end; } U32Vec;
typedef struct Opts { u8 any_a, any_b; char p2[2]; u32 a, b; } Opts;
typedef struct Self { char p0[0x30]; ItemVec items; } Self;
extern void ts4_vector_realloc_insert_88263908(U32Vec *vector, u32 *where, const u32 *value, int count, int flag);
void f(Self *self, const Opts *opts, const PairVec *conds, U32Vec *out);
static __forceinline u32 size(const U32Vec *v) { return v->last - v->first; }
static __forceinline void push_back(U32Vec *v, const u32 *value)
{
    if (v->last != v->end) {
        if (v->last) *v->last = *value;
        v->last = v->last + 1;
    } else {
        ts4_vector_realloc_insert_88263908(v, v->last, value, 1, 1);
    }
}
static __forceinline Pair *mismatch(Pair *c, Pair *ce, const Item *it, const Def *def)
{
        for (; c != ce; ++c) {
            if (c->key != 0xD7195E46) {
                u32 n = it->last, i = it->first;
                for (; i < n; ++i) {
                    Pair *p = &def->pairs[i];
                    if (p->key == c->key && p->value == c->value) break;
                }
                if (i == n) break;
            } else if (c->value != it->group) break;
        }
        return c;
}
void f(Self *self, const Opts *opts, const PairVec *conds, U32Vec *out)
{
    Item *next;
    for (next = self->items.first; next != self->items.last; ) {
        Item *it = next;
        u32 id;
        Def *def;
        Pair *c, *ce;
        u32 k;
        ++next;
        id = it->id;
        if (id == 0) continue;
        def = it->def;
        if (def->b10 == 1) continue;
        if (!opts->any_a && def->w8 != opts->a) continue;
        if (!opts->any_b && def->w4 != opts->b) continue;
        ce = conds->last; c = conds->first;
        c = mismatch(c, ce, it, def);
        if (c != ce) continue;
        for (k = 0; k < size(out); ++k) {
            Item *other = &self->items.first[out->first[k] & 0x3fff];
            if (other->group == it->group) {
                if (other->def->w4 > def->w4) out->first[k] = id;
                break;
            }
        }
        if (k == size(out)) push_back(out, &it->id);
    }
}
