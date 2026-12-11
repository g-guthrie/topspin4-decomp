/* Swing_DLL.xex 0x886BEBC8-0x886BECC4 (vtable lbl_880F4340 slot 1): set up an item pool from the
 * owner context count n: ts4_pool_init_8826B188(&o->f1c, n); then an inline pool init at +0x04: allocate n
 * 0x80-byte items (ts4_elem80_array_new_88270D28), store buf/buf_end, resize the item-pointer vector to n (inline
 * erase via the fn_88562DC0 copy idiom, else ts4_u32vec_fill_insert_88281CA8 with a zero value),
 * set cur = first and point slot i at item i; finally call fn_886BEA58(o, *it) for every slot.
 * Matched (nmo10): LTCG /Oc, context pp1_pool_primer.c, as a C++ member with an inline
 * Pool::init (the pool sub-object explains the +0x04 base register); slots indexed p[i].
 */
typedef unsigned int u32;
#ifndef _MSC_VER
#define __forceinline inline
#endif
struct Q5sNmo10RbItem { char b[0x80]; };
struct Q5sNmo10RbCtx { char pad[0x44]; int count; };
struct Q5sNmo10RbOwner { char pad[0x68]; Q5sNmo10RbCtx *ctx; };
template <class T> struct Q5sNmo10RbVec;
extern "C" void ts4_pool_init_8826B188(void *p, int n);
extern "C" Q5sNmo10RbItem *ts4_elem80_array_new_88270D28(int n);
extern "C" void ts4_u32vec_fill_insert_88281CA8(void *v, Q5sNmo10RbItem **where, u32 n, Q5sNmo10RbItem *const *val);
extern "C" void fn_886BEA58(void *self, Q5sNmo10RbItem *it);
extern "C" void *fn_88562DC0(void *d, const void *s, u32 n);
static __forceinline Q5sNmo10RbItem **q5s_nmo10_rb_copy(Q5sNmo10RbItem **first, Q5sNmo10RbItem **last, Q5sNmo10RbItem **dest)
{
    if (first == last) {
        return dest;
    } else {
        u32 n = (u32)((char *)last - (char *)first);
        dest = (Q5sNmo10RbItem **)fn_88562DC0(dest, first, n);
        return (Q5sNmo10RbItem **)((char *)dest + n);
    }
}
template <class T> struct Q5sNmo10RbVec {
    T *first; T *last; T *cap;
    __forceinline T *begin() { return first; }
    __forceinline T *end() { return last; }
    __forceinline u32 size() { return (u32)(last - first); }
    __forceinline T *erase(T *f, T *l) { T *p = q5s_nmo10_rb_copy(l, last, f); last = p; return f; }
    __forceinline void resize(u32 n, T val) {
        if (n < size()) erase(begin() + n, end());
        else ts4_u32vec_fill_insert_88281CA8(this, end(), n - size(), &val);
    }
    __forceinline void resize(u32 n) { resize(n, T()); }
};
struct Q5sNmo10RbPool {
    Q5sNmo10RbVec<Q5sNmo10RbItem *> v;    /* 0x00 */
    Q5sNmo10RbItem *buf;          /* 0x0c */
    Q5sNmo10RbItem *buf_end;      /* 0x10 */
    Q5sNmo10RbItem **cur;         /* 0x14 */
    __forceinline void init(int n) {
        int i;
        Q5sNmo10RbItem **p;
        buf = ts4_elem80_array_new_88270D28(n);
        buf_end = buf + n;
        v.resize(n);
        p = v.first;
        cur = p;
        for (i = 0; i < n; i++)
            p[i] = &buf[i];
    }
};
struct Q5sNmo10RbObj {
    u32 vt;
    Q5sNmo10RbPool pool;          /* 0x04 */
    char f1c[0x18];       /* 0x1c */
    Q5sNmo10RbOwner *owner;       /* 0x34 */
    void setup();
};
void Q5sNmo10RbObj::setup()
{
    Q5sNmo10RbCtx *c = owner->ctx;
    ts4_pool_init_8826B188(f1c, c->count);
    pool.init(c->count);
    {
        Q5sNmo10RbItem **it;
        Q5sNmo10RbItem **e = pool.v.end();
        for (it = pool.v.begin(); it != e; it++)
            fn_886BEA58(this, *it);
    }
}
