/* Renderer key registry (the object at lbl_88D45A6C): a second registry of u32 keys, vector at +0x1C.
 * Removing a key drops it from the active key module (lbl_88D45A70) first. Sister of
 * ts4_key_module_remove_886ED5B0. LTCG route, /Oc. */
typedef unsigned int u32;
typedef struct Ts4KeyVec { u32 *first; u32 *last; u32 *reserved; u32 *end; } Ts4KeyVec;
typedef struct Ts4KeyRegistry {
    char pad_0000[0x1C];
    Ts4KeyVec keys;         /* +0x1C V 886EEFF8 886FA908 */
} Ts4KeyRegistry;

extern Ts4KeyRegistry *lbl_88D45A6C;
extern void ts4_key_module_remove_886ED5B0(u32 key);
extern u32 *ts4_find_u32_1c_886EBDF0(char *self, u32 key);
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

/* 0x886EEFF8: unregister a key: remove it from the key module, then from the registry's own list. */
void ts4_key_registry_remove_886EEFF8(u32 key)
{
    Ts4KeyRegistry *r;
    ts4_key_module_remove_886ED5B0(key);
    r = lbl_88D45A6C;
    if (r) {
        u32 *it = ts4_find_u32_1c_886EBDF0((char *)r, key);
        if (r->keys.last != it)
            ts4_key_vec_erase(&r->keys, it);
    }
}
