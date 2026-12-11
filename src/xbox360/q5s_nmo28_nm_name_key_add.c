/* 0x887A1238: add a (crc32, name) key to self->keys (vector at +0xAC) unless
 * ts4_loop_call_seq_u32_offb0_88779E30 already finds the name. Grows the vector by 0x20 when full,
 * copies the name (fn_8818EB10), builds the key's own string from the
 * manager returned by fn_881519D0, hashes it with crc32 (seed 0), releases
 * the temporary, pushes the key (fn_88214270) and releases the key string.
 * Route: ltcg, /Oc.
 * Lever (DJ): fn_881519D0 declared __declspec(noalias); that moves the dead
 * key.hash = 0 store after the `mr r30,r3` of the string copy's result (the
 * nmo26 draft k14 was 2 off with the store first). */
#ifdef _MSC_VER
#define Q5S_NMO28_NK_NOALIAS __declspec(noalias)
#else
#define Q5S_NMO28_NK_NOALIAS
#endif
#include "fam4_refstr.h"
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo28NkStr { char *p; } Q5sNmo28NkStr;
typedef struct Q5sNmo28NkKey { u32 hash; Q5sNmo28NkStr name; } Q5sNmo28NkKey;
typedef struct Q5sNmo28NkVec { Q5sNmo28NkKey *begin, *end, *cap; } Q5sNmo28NkVec;
typedef struct Q5sNmo28NkSelf { u8 pad[0xac]; Q5sNmo28NkVec keys; } Q5sNmo28NkSelf;
typedef struct Q5sNmo28NkMgr Q5sNmo28NkMgr;
typedef struct Q5sNmo28NkMgrVt { void *s[4]; char *(*get)(Q5sNmo28NkMgr *m); } Q5sNmo28NkMgrVt;
struct Q5sNmo28NkMgr { Q5sNmo28NkMgrVt *vt; };
extern void ts4_loop_call_seq_u32_offb0_88779E30(Q5sNmo28NkSelf *self, const Q5sNmo28NkStr *name, u32 *found);
extern void fn_88215F60(Q5sNmo28NkVec *v, int n);
extern Q5sNmo28NkStr *fn_8818EB10(Q5sNmo28NkStr *dst, const Q5sNmo28NkStr *src);
extern Q5S_NMO28_NK_NOALIAS Q5sNmo28NkMgr *fn_881519D0(void);
extern void ts4_if_call_seq_u32_off0_8819B0C8(Q5sNmo28NkStr *dst, const Q5sNmo28NkStr *src);
extern u32 ts4_crc32_cstr_seed_88608590(u32 seed, const char *s);
extern void fn_88214270(Q5sNmo28NkVec *v, Q5sNmo28NkKey *k);

void ts4_name_key_add_887A1238(Q5sNmo28NkSelf *self, const Q5sNmo28NkStr *name)
{
    Q5sNmo28NkVec *v;
    Q5sNmo28NkStr *t;
    {
        u32 found = 0;
        ts4_loop_call_seq_u32_offb0_88779E30(self, name, &found);
        if (found != 0)
            return;
    }
    v = &self->keys;
    if (v->cap - v->begin == v->end - v->begin)
        fn_88215F60(v, (v->end - v->begin) + 0x20);
    {
    Q5sNmo28NkStr tmp;
    t = fn_8818EB10(&tmp, name);
    {
    Q5sNmo28NkKey key;
    key.hash = 0;
    {
        Q5sNmo28NkMgr *m = fn_881519D0();
        key.name.p = m->vt->get(m) + 0x10;
    }
    ts4_if_call_seq_u32_off0_8819B0C8(&key.name, t);
    {
        u32 h = ts4_crc32_cstr_seed_88608590(0, key.name.p);
        char *tp = t->p;
        key.hash = h;
        ts4_str_release(tp);
    }
    fn_88214270(v, &key);
    ts4_str_release(key.name.p);
    }
    }
}
