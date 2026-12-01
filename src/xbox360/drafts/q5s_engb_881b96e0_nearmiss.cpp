/* nearmiss: ~80 diff lines (fn_check_ltcg /Oc); 0x881B96E0 vector<24-byte item>::_Insert_n (realloc path
 * 0x881B9EA0 matched). Same blocker as 0x881A6E70: the target hoists 'mr r8,r31' (shared dest = old end)
 * above the branch, and n/cap use r11/r10 swapped; perm_auto --targeted 600 s found nothing. */
inline void *operator new(unsigned int, void *p) { return p; }
struct Item {
    int w[6];
    Item &operator=(const Item &o) {
        w[0] = o.w[0]; w[1] = o.w[1]; w[2] = o.w[2]; w[3] = o.w[3]; w[4] = o.w[4]; w[5] = o.w[5];
        return *this;
    }
};
struct Vec { Item *begin; Item *end; Item *cap; };
extern "C" void ts4_vector_realloc_insert_881B9EA0(Vec *v, Item *where, const Item *val, unsigned n);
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
extern "C" void ts4_vector_insert_n_881B96E0(Vec *v, Item *where, unsigned n, const Item *val)
{
    if (n == 0) return;
    if ((unsigned)(v->cap - v->end) >= n) {
        Item tmp = *val;
        Item *oldend = v->end;
        if ((unsigned)(oldend - where) > n) {
            v->end = ucopy(oldend - n, oldend, oldend);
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
        ts4_vector_realloc_insert_881B9EA0(v, where, val, n);
    }
}
