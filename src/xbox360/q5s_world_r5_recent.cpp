/* World subsystem, round 5: recent-id list touch (std::vector<u32> find/erase/push_back; C++, LTCG, /Oc). */
#include "include/ts4/ts4.h"
typedef unsigned int u32;
extern "C" void ts4_vector_realloc_insert_88263908(void *vec, void *where, void *item, int count, int flag);
extern "C" void *fn_88562DC0(void *dst, const void *src, u32 n);
struct Q5R5Vec {
    u32 *first, *last, *cap;
    u32 *begin() { return first; }
    u32 *end() { return last; }
    void push_back(const u32 &v)
    {
        u32 *p = last;
        if (p != cap) {
            if (p) *p = v;
            last++;
        } else
            ts4_vector_realloc_insert_88263908(this, p, (void *)&v, 1, 1);
    }
    u32 *erase(u32 *where)
    {
        u32 *n = where + 1;
        if (n != last)
            fn_88562DC0(where, n, (char *)last - (char *)n);
        last--;
        return where;
    }
};
static inline u32 *q5r5_find(u32 *f, u32 *l, const u32 &v)
{
    for (; f != l; ++f)
        if (*f == v)
            break;
    return f;
}
struct Q5R5Recent {
    char p0[0x20];
    Q5R5Vec seen;
    Q5R5Vec order;
    void touch(u32 id);
};
void Q5R5Recent::touch(u32 id)
{
    u32 *p, *e;
    e = seen.end();
    for (p = seen.begin(); p != e; p++)
        if (*p == id)
            return;
    e = order.end();
    for (p = order.begin(); p != e; p++) {
        if (*p == id) {
            order.erase(p);
            order.push_back(id);
            return;
        }
    }
    seen.push_back(id);
}
