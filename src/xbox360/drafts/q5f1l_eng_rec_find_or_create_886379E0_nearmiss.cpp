/* nearmiss: 2 off (perm n/a for a C++ member); plain /Oc; target loads vec.last via this (lwz 0x64) before taking &vec, ours takes &vec first and loads last through it; all this-based spellings give 11 off (register shuffle) */
/* Q5 F1l: Swing_DLL.xex 0x886379E0 (eng): find-or-create a 0x114-byte keyed record in the vector at +0x60 under the
 * lock at +0x84. Found: return it. Not found and create == 0: return 0. With spare capacity a fresh record is
 * reset to the key and appended; with a full vector the first idle record (no users, first slot unused) is reset
 * and reused, else 0. */
typedef unsigned int u32;
typedef unsigned char u8;
#ifdef _MSC_VER
extern "C" void *memcpy(void *dst, const void *src, u32 n);
#pragma intrinsic(memcpy)
#else
#include <string.h>
#endif
struct Q5f1lRecSlot {
    u32 a, b; int c; u32 d;
    Q5f1lRecSlot() { a = 0; b = 0; }
};
struct Q5f1lRec {
    u32 key;                /* +0x000 */
    u32 f4;                 /* +0x004 */
    u32 f8;                 /* +0x008 */
    int users;              /* +0x00C */
    Q5f1lRecSlot slot[16];  /* +0x010 */
    u8 b110, b111, b112;    /* +0x110 */
    void reset(u32 k)
    {
        key = k;
        f4 = 0;
        f8 = 0;
        users = 0;
        for (int i = 0; i < 16; i++)
            slot[i].c = 0;
        b110 = 0;
        b111 = 0;
        b112 = 0;
    }
};
struct Q5f1lRecVec;
extern "C" void fn_8827C1A0(Q5f1lRecVec *v, Q5f1lRec *where, const Q5f1lRec *val);
struct Q5f1lRecVec {
    Q5f1lRec *first, *last, *end;
    u32 size() const { return last - first; }
    u32 capacity() const { return end - first; }
    void push_back(const Q5f1lRec &r)
    {
        if (last != end) {
            if (last)
                memcpy(last, &r, sizeof(Q5f1lRec));
            last++;
        } else
            fn_8827C1A0(this, last, &r);
    }
};
struct Q5f1lRecLock {
    virtual void f0();
    virtual void lock();
    virtual void unlock();
};
struct Q5f1lRecOwner {
    char pad0[0x60];
    Q5f1lRecVec recs;       /* +0x60 */
    char pad6c[0x18];
    Q5f1lRecLock lk;        /* +0x84 */
    Q5f1lRec *find_or_create(const u32 *key, u8 create);
};
Q5f1lRec *Q5f1lRecOwner::find_or_create(const u32 *key, u8 create)
{
    Q5f1lRecLock *l = &lk;
    l->lock();
    Q5f1lRecVec *v = &recs;
    Q5f1lRec *last = v->last;
    Q5f1lRec *first = v->first;
    Q5f1lRec *it;
    for (it = first; last != it; ++it)
        if (*key == it->key) {
            l->unlock();
            return it;
        }
    if (!create) {
        l->unlock();
        return 0;
    }
    Q5f1lRec *end = v->end;
    if ((int)(last - first) == (int)(end - first)) {
        for (; last != first; ++first)
            if (first->users == 0 && first->slot[0].c == 0) {
                first->reset(*key);
                l->unlock();
                return first;
            }
        l->unlock();
        return 0;
    }
    Q5f1lRec r;
    r.reset(*key);
    if (last != end) {
        if (last)
            memcpy(last, &r, sizeof(Q5f1lRec));
        v->last++;
    } else
        fn_8827C1A0(v, last, &r);
    Q5f1lRec *back = v->last;
    l->unlock();
    return back - 1;
}
