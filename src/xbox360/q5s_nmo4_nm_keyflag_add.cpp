/* Swing_DLL.xex 0x887D5628: add a {key, flag} entry to an owner's 0x14-byte entry vector unless the key is present.
 * Scans [first, last) for an entry whose key (+0x4) equals *key and returns if one is found. Otherwise appends a
 * zeroed entry (in place when there is room, else through ts4_vector_grow_append_8827A650) and writes the key and
 * the flag (+0x10) into the new last entry.
 * LTCG route, /Oc. The key is copied with memcpy through a cached `last` (lever D): a plain `back->key = *key`
 * schedules the flag byte store first (2 off). */
#ifdef _MSC_VER
extern "C" void *memcpy(void *, const void *, unsigned int);
#else
#include <string.h>
#endif

struct Q5sKeyFlag_Entry {
    unsigned int f0;
    unsigned int key;   /* +0x4 */
    unsigned int f8;
    unsigned int fc;
    unsigned char flag; /* +0x10 */
    Q5sKeyFlag_Entry() : f0(0), key(0), f8(0), fc(0), flag(0) {}
};

struct Q5sKeyFlag_Vec {
    Q5sKeyFlag_Entry *first;
    Q5sKeyFlag_Entry *last;
    Q5sKeyFlag_Entry *end;
};

struct Q5sKeyFlag_Owner {
    unsigned char pad0[0x10];
    Q5sKeyFlag_Vec items; /* +0x10 */
};

extern "C" void ts4_vector_grow_append_8827A650(Q5sKeyFlag_Vec *v, Q5sKeyFlag_Entry *where, const Q5sKeyFlag_Entry *val);

static inline void q5s_keyflag_push(Q5sKeyFlag_Vec *v, const Q5sKeyFlag_Entry &e)
{
    if (v->last != v->end) {
        if (v->last)
            *v->last = e;
        v->last++;
    } else {
        ts4_vector_grow_append_8827A650(v, v->last, &e);
    }
}

/* 0x887D5628 */
extern "C" void ts4_glue_keyflag_add_887D5628(Q5sKeyFlag_Owner *self, const unsigned int *key, unsigned char flag)
{
    Q5sKeyFlag_Entry *it;
    for (it = self->items.first; it != self->items.last; ++it)
        if (*key == it->key)
            return;
    q5s_keyflag_push(&self->items, Q5sKeyFlag_Entry());
    Q5sKeyFlag_Entry *last = self->items.last;
    memcpy(&last[-1].key, key, 4);
    last[-1].flag = flag;
}
