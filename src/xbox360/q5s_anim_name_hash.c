/* Animation glue: named-entry lookups by CRC32 name hash (Swing_DLL.xex, LTCG unit, /Oc). */
typedef unsigned int u32;

/* An entry whose first word is its name string. */
typedef struct Ts4AnimNamedEntry { const char *name; } Ts4AnimNamedEntry;
/* Table of entry pointers: +0xC entries, +0x10 count. */
typedef struct Ts4AnimNamedTable {
    char pad_0000[0xC];
    Ts4AnimNamedEntry **entries; /* +0xC */
    u32 count;                   /* +0x10 */
} Ts4AnimNamedTable;
/* One-word hash key, passed by reference. */
typedef struct Ts4AnimNameKey { u32 hash; } Ts4AnimNameKey;

u32 ts4_crc32_cstr_seed_88608590(u32 seed, const char *s);

/* 0x88645A68: index of the first entry whose CRC32(name, seed 0) equals key->hash, or -1. */
int ts4_anim_find_entry_by_name_hash_88645A68(Ts4AnimNamedTable *t, const Ts4AnimNameKey *key)
{
    int r = -1;
    u32 n = t->count;
    u32 i;
    for (i = 0; i < n; i++) {
        Ts4AnimNameKey k = *key;
        if (ts4_crc32_cstr_seed_88608590(0, t->entries[i]->name) == k.hash) {
            r = i;
            break;
        }
    }
    return r;
}
