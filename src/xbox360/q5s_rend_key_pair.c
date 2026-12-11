/* Renderer: bind a pair of key-module entries to an owner record. LTCG route, /Oc. */
typedef unsigned int u32;

/* Entry of the key module's pointer vector. */
typedef struct Ts4KeyEntry {
    u32 f_00;
    u32 key;                /* +0x04 V 886F3798 */
} Ts4KeyEntry;
/* Renderer key module (lbl_88D45A70, see q5s_rend_key_module.c): entry pointer vector at +0x64. */
typedef struct Ts4KeyModuleEntries {
    char pad_0000[0x64];
    Ts4KeyEntry **begin;    /* +0x64 V 886F3798 */
    Ts4KeyEntry **end;      /* +0x68 V 886F3798 */
} Ts4KeyModuleEntries;
extern Ts4KeyModuleEntries *lbl_88D45A70;

typedef struct Ts4KeyPairSource {
    char pad_0000[0x20];
    u32 key_a;              /* +0x20 V 886F3798 */
    u32 f_24;
    u32 key_b;              /* +0x28 V 886F3798 */
} Ts4KeyPairSource;
typedef struct Ts4KeyPairBinding {
    u32 f_00;
    Ts4KeyEntry *entry_a;   /* +0x04 V 886F3798 */
    Ts4KeyEntry *entry_b;   /* +0x08 V 886F3798 */
    Ts4KeyPairSource *source; /* +0x0C V 886F3798 */
} Ts4KeyPairBinding;

#ifdef _MSC_VER
#define TS4_REND_FI static __forceinline
#else
#define TS4_REND_FI static inline
#endif

TS4_REND_FI Ts4KeyEntry *ts4_key_entry_find_in(Ts4KeyEntry **it, Ts4KeyEntry **end, u32 key)
{
    for (; it != end; ++it) {
        Ts4KeyEntry *e = *it;
        if (key == e->key) return e;
    }
    return 0;
}
TS4_REND_FI Ts4KeyEntry *ts4_key_entry_find(Ts4KeyModuleEntries *m, u32 key)
{
    Ts4KeyEntry **end = m->end;
    return ts4_key_entry_find_in(m->begin, end, key);
}

/* 0x886F3798: remember the source and resolve its two keys to key-module entries (0 when unknown). */
void ts4_rend_key_pair_bind_886F3798(Ts4KeyPairBinding *b, Ts4KeyPairSource *source)
{
    Ts4KeyModuleEntries *m;
    u32 key;
    b->source = source;
    if (!source) return;
    key = source->key_a;
    m = lbl_88D45A70;
    b->entry_a = ts4_key_entry_find(m, key);
    key = source->key_b;
    b->entry_b = ts4_key_entry_find(m, key);
}
