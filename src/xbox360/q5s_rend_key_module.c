/* Renderer key module (the object at lbl_88D45A70): a registry of u32 keys in the vector at +0x54.
 * Companion of ts4_key_module_add_unique_886F62B8. LTCG route, /Oc. */
typedef unsigned int u32;
typedef struct Ts4KeyVec { u32 *first; u32 *last; u32 *reserved; u32 *end; } Ts4KeyVec;
typedef struct Ts4KeyModule {
    char pad_0000[0x54];
    Ts4KeyVec keys;         /* +0x54 V 886F62B8 886ED5B0 */
} Ts4KeyModule;

extern Ts4KeyModule *lbl_88D45A70;
extern u32 *ts4_find_u32_54_886EBFC0(char *self, u32 key);
extern void *fn_88562DC0(void *dst, const void *src, u32 n);    /* CRT memmove */

static __inline u32 *ts4_key_vec_end(Ts4KeyVec *v) { return v->last; }

/* vector<u32>::erase(it): close the gap and drop the last element. */
static __inline void ts4_key_vec_erase(Ts4KeyVec *v, u32 *it)
{
    u32 *next = it + 1;
    u32 *last = ts4_key_vec_end(v);
    if (next != last)
        fn_88562DC0(it, next, (u32)((char *)last - (char *)next));
    v->last--;
}

/* 0x886ED5B0: remove a key from the active module's key list, if the module exists and holds it. */
void ts4_key_module_remove_886ED5B0(u32 key)
{
    Ts4KeyModule *m = lbl_88D45A70;
    if (m) {
        u32 *it = ts4_find_u32_54_886EBFC0((char *)m, key);
        if (m->keys.last != it)
            ts4_key_vec_erase(&m->keys, it);
    }
}
