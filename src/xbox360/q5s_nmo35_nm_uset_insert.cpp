/* Swing_DLL.xex 0x88803340 (0x98, LTCG /Oc): insert a u32 key into the unique-key vector at +0x1c unless it is
 * already there (ts4_find_u32_88165170). Returns true when the key was already present. The comparison must be
 * written `end != find(...)` (the other operand order swaps the subf operands).
 * Swing_DLL.xex 0x88803598 (0x74): notify once per name. Unless `force` is true, hash *name (crc32, seed 0) and
 * insert it into the key set at +0x2c (when there is one); if it was already present, return. Otherwise call
 * vtable slot 15 (+0x3c) with (this, name). `force != true` gives the target's `cmplwi 1`; the set pointer is
 * tested as a signed word (`cmpwi`), which only a signed pointer-sized integer copy of the member reproduces (a pointer test gives
 * cmplwi, 1 off). __declspec(noinline) keeps the insert out of line as in the target. */
#ifndef _MSC_VER
#define __declspec(x)
typedef long q5s_nmo35_sword;
#else
typedef int q5s_nmo35_sword;
#endif
typedef unsigned int u32;
extern "C" u32 ts4_crc32_cstr_seed_88608590(u32 seed, const char *s);
extern "C" u32 *ts4_find_u32_88165170(u32 *first, u32 *last, const u32 *val);
extern "C" void ts4_vector_realloc_insert_88263908(void *vec, void *where, void *item, int count, int flag);
struct Q5sNmo35UVec {
    u32 *first;
    u32 *last;
    u32 *cap;
    void push_back(const u32 &v)
    {
        if (last != cap) {
            u32 *p = last;
            if (p)
                *p = v;
            ++last;
        } else
            ts4_vector_realloc_insert_88263908(this, last, (void *)&v, 1, 1);
    }
};
struct Q5sNmo35USet {
    char pad[0x1c];
    Q5sNmo35UVec v;
};
extern "C" __declspec(noinline) bool ts4_uset_insert_88803340(Q5sNmo35USet *s, const u32 &key)
{
    u32 *end = s->v.last;
    bool found = end != ts4_find_u32_88165170(s->v.first, end, &key);
    if (!found)
        s->v.push_back(key);
    return found;
}
struct Q5sNmo35NObj;
struct Q5sNmo35NObjVt { void *s[15]; void (*notify)(Q5sNmo35NObj *self, const char **name); };
struct Q5sNmo35NObj { Q5sNmo35NObjVt *vt; char pad[0x28]; Q5sNmo35USet *set; };
extern "C" void ts4_notify_once_88803598(Q5sNmo35NObj *o, const char **name, bool force)
{
    if (force != true) {
        q5s_nmo35_sword set = (q5s_nmo35_sword)o->set;
        if (set != 0) {
            u32 h = ts4_crc32_cstr_seed_88608590(0, *name);
            if (ts4_uset_insert_88803340((Q5sNmo35USet *)set, h))
                return;
        }
    }
    o->vt->notify(o, name);
}
