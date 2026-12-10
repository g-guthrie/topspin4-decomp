/* Swing_DLL.xex 0x88658338: register a stat entry for a name hash. Under the owner's lock (+0x24, virtual
   enter/leave): refuse when an entry with that hash is already in the pointer vector at +0x44 or the hash is
   not in the sorted self-relative hash table at +0xa8 (binary search); otherwise allocate a 0xc-byte entry on
   the main heap, construct it with (hash, value, owner word) and append it. Returns 1 when added.
   Codegen notes:
   - the hash is a 4-byte struct passed by value (r4). With a plain u32 the compiler substitutes the constant
     0xDEC70121 for the key in the equal arm (28 instructions off);
   - the two arms construct two classes whose identical constructors the linker folded (/OPT:ICF) to
     0x88657F68: with one symbol cl merges both arms into one allocation with a selected last argument, so the
     second arm calls the alias ts4_init_pair_88657F68_icf_b (spec "aliases");
   - the table probe goes through a named element pointer read twice (v local: 2 instructions off). */
typedef unsigned int u32;
typedef struct Q5f2bHash { u32 v; } Q5f2bHash;
typedef struct Q5f2bLock Q5f2bLock;
typedef struct Q5f2bLockVt { void (*f0)(Q5f2bLock *); void (*enter)(Q5f2bLock *); void (*leave)(Q5f2bLock *); } Q5f2bLockVt;
struct Q5f2bLock { const Q5f2bLockVt *vt; };
typedef struct Q5f2bEntry { u32 key; u32 a; u32 b; } Q5f2bEntry;
typedef struct Q5f2bEntryVec { Q5f2bEntry **first; Q5f2bEntry **last; Q5f2bEntry **end; } Q5f2bEntryVec;
typedef struct Q5f2bKeyTable { int rel; int n; } Q5f2bKeyTable;
typedef struct Q5f2bStatOwner {
    char pad0[0x1c];
    u32 special_arg;        /* +0x1c: constructor argument for hash 0xDEC70121 */
    char pad20[4];
    Q5f2bLock lock;         /* +0x24 */
    char pad28[0x1c];
    Q5f2bEntryVec entries;  /* +0x44 */
    u32 default_arg;        /* +0x50: constructor argument for every other hash */
    char pad54[0x54];
    Q5f2bKeyTable *keys;    /* +0xa8: sorted hashes */
} Q5f2bStatOwner;
extern void *lbl_88D45B38;
extern void *ts4_node_dispatch_with_target_88613268(void *heap, u32 size, u32 alignment, u32 flags, u32 pool);
extern Q5f2bEntry *ts4_init_pair_88657F68(Q5f2bEntry *self, Q5f2bHash key, u32 value, u32 arg);
extern Q5f2bEntry *ts4_init_pair_88657F68_icf_b(Q5f2bEntry *self, Q5f2bHash key, u32 value, u32 arg);
extern void ts4_vector_grow_append_scalar4_88174A38(Q5f2bEntryVec *v, Q5f2bEntry **pos, Q5f2bEntry **val);
static __inline Q5f2bEntry *q5f2b_find_entry(Q5f2bStatOwner *s, u32 key)
{
    Q5f2bEntry **end = s->entries.last, **it;
    for (it = s->entries.first; it != end; ++it)
        if ((*it)->key == key) return *it;
    return 0;
}
static __inline int q5f2b_key_known(Q5f2bKeyTable *t, u32 key)
{
    int lo = 0, hi = t->n - 1;
    while (lo <= hi) {
        int mid = (lo + hi) / 2;
        const u32 *p = &((u32 *)((char *)t + t->rel))[mid];
        if (*p == key) return 1;
        if (*p < key) lo = mid + 1; else hi = mid - 1;
    }
    return 0;
}
static __inline void q5f2b_push(Q5f2bEntryVec *v, Q5f2bEntry *val)
{
    if (v->last != v->end) {
        if (v->last) *v->last = val;
        v->last++;
    } else {
        ts4_vector_grow_append_scalar4_88174A38(v, v->last, &val);
    }
}
static __inline Q5f2bEntry *q5f2b_new_entry(Q5f2bHash key, u32 value, u32 arg)
{
    Q5f2bEntry *p = (Q5f2bEntry *)ts4_node_dispatch_with_target_88613268(lbl_88D45B38, 0xc, 4, 0, 2);
    return p ? ts4_init_pair_88657F68(p, key, value, arg) : 0;
}
static __inline Q5f2bEntry *q5f2b_new_special_entry(Q5f2bHash key, u32 value, u32 arg)
{
    Q5f2bEntry *p = (Q5f2bEntry *)ts4_node_dispatch_with_target_88613268(lbl_88D45B38, 0xc, 4, 0, 2);
    return p ? ts4_init_pair_88657F68_icf_b(p, key, value, arg) : 0;
}
int ts4_stat_add_entry_88658338(Q5f2bStatOwner *s, Q5f2bHash key, u32 value)
{
    Q5f2bLock *lock = &s->lock;
    lock->vt->enter(lock);
    if (!q5f2b_find_entry(s, key.v) && q5f2b_key_known(s->keys, key.v)) {
        Q5f2bEntry *e;
        if (key.v != 0xDEC70121) e = q5f2b_new_entry(key, value, s->default_arg);
        else e = q5f2b_new_special_entry(key, value, s->special_arg);
        q5f2b_push(&s->entries, e);
        lock->vt->leave(lock);
        return 1;
    }
    lock->vt->leave(lock);
    return 0;
}
