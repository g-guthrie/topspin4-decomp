/* nearmiss: 93 off (fn_check_ltcg /Oc, pool primer context); 0x881A6E70 vector<64-byte vec4x4>::_Insert_n.
 * Only difference: the target hoists 'mr r8,r31' (dest = old end, shared by the first loop of both
 * branches) above the n_after compare; ours copies it inside each branch, which shifts the
 * branch-A loop registers by one. Tried: oldend/v->end as dest, cached n_after, src local,
 * ++first/++dest order, decl order. Sister 0x881B96E0 has the same blocker (perm_auto 600 s, 242
 * candidates, no gain). Blocker: regalloc/hoist of the shared dest copy (tool-limit class). */
inline void *operator new(unsigned int, void *p) { return p; }
#include "vx1_vector.h"
struct Item {
    __vector4 r[4];
    Item &operator=(const Item &o) {
        r[0] = o.r[0]; r[1] = o.r[1]; r[2] = o.r[2]; r[3] = o.r[3];
        return *this;
    }
};
struct Vec { Item *begin; Item *end; Item *cap; };
extern "C" void ts4_vector_realloc_insert_881A6858(Vec *v, Item *where, const Item *val, unsigned n, unsigned char at_end);
static __forceinline Item *ucopy(Item *first, Item *last, Item *dest)
{
    for (; first != last; ++dest, ++first)
        new (dest) Item(*first);
    return dest;
}
static __forceinline Item *ufill(Item *dest, unsigned n, const Item *val)
{
    for (; n; --n, ++dest)
        new (dest) Item(*val);
    return dest;
}
static __forceinline Item *copy_backward(Item *first, Item *last, Item *dest)
{
    for (int k = last - first; k > 0; --k) *--dest = *--last;
    return dest;
}
static __forceinline void fill(Item *first, Item *last, const Item &val)
{
    for (; first != last; ++first) *first = val;
}
extern "C" void ts4_vector_insert_n_881A6E70(Vec *v, Item *where, unsigned n, const Item *val)
{
    if (n == 0) return;
    if ((unsigned)(v->cap - v->end) >= n) {
        Item tmp = *val;
        Item *oldend = v->end;
        if ((unsigned)(oldend - where) > n) {
            ucopy(oldend - n, oldend, oldend);
        v->end += n;
            copy_backward(where, oldend - n, oldend);
            fill(where, where + n, tmp);
        } else {
            ufill(oldend, n - (oldend - where), &tmp);
            v->end += n - (oldend - where);
            ucopy(where, oldend, v->end);
            v->end += oldend - where;
            fill(where, oldend, tmp);
        }
    } else {
        ts4_vector_realloc_insert_881A6858(v, where, val, n, 0);
    }
}
