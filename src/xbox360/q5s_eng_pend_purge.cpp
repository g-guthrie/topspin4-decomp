/* Engine: purge every pending entry (vector at +0x4a0, 0x14-byte elements) whose "done" byte (+0x11)
 * is clear: release its name string (rep header 0x10 before the data, ts4_registry_dispatch_888860A0),
 * clear the entry and erase it (tail copied down field by field, divw count + ctr loop).
 * Matching notes: an explicit field-by-field operator= (a struct copy becomes a 5-word loop); `last`
 * cached in a local and re-read only after the erase. */
typedef unsigned int u32;
typedef unsigned char u8;
extern "C" void ts4_registry_dispatch_888860A0(void *rep);
struct Ts4PendEntry {
    char *name; u32 f4; u32 f8; u32 fc; u8 f10; u8 done;
    Ts4PendEntry &operator=(const Ts4PendEntry &o) { name = o.name; f4 = o.f4; f8 = o.f8; fc = o.fc; f10 = o.f10; done = o.done; return *this; }
};
struct Ts4PendVec { Ts4PendEntry *first; Ts4PendEntry *last; };
struct Ts4PendOwner { u8 pad_000[0x4a0]; Ts4PendVec pend; };
static inline Ts4PendEntry *pend_copy(Ts4PendEntry *first, Ts4PendEntry *last, Ts4PendEntry *dest)
{
    int n;
    for (n = last - first; 0 < n; --n, ++dest, ++first)
        *dest = *first;
    return dest;
}
static inline void pend_erase(Ts4PendVec *v, Ts4PendEntry *it)
{
    if (it + 1 != v->last)
        pend_copy(it + 1, v->last, it);
    --v->last;
}
extern "C" void ts4_pend_purge_8863CE58(Ts4PendOwner *o)
{
    Ts4PendEntry *last = o->pend.last;
    Ts4PendEntry *it = o->pend.first;
    while (it != last) {
        if (!it->done) {
        if (it->name)
            ts4_registry_dispatch_888860A0(it->name - 0x10);
        it->fc = 0;
        it->f10 = 0;
        it->name = 0;
        it->f4 = 0;
        pend_erase(&o->pend, it);
        last = o->pend.last;
        } else {
            ++it;
        }
    }
}
