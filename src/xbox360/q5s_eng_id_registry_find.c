/* Engine: under the registry lock (+0x120, vtable slots 1/2) return the first owner in owners[0..count)
 * (+0x30, count at +0x124) whose id (+0x20) equals `id` or whose zero-terminated 30-word alias list
 * (+0x6c) contains it; 0 when none. Callers: d7x_spawn_formatted_task_8861E9C0.c, cx13_core_b.c.
 * Matching notes: the alias scan is an inline helper with a u8 found flag and an `end != p` test. */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Ts4Lock Ts4Lock;
typedef struct Ts4LockVt { void (*slot0)(Ts4Lock *); void (*Lock)(Ts4Lock *); void (*Unlock)(Ts4Lock *); } Ts4LockVt;
struct Ts4Lock { const Ts4LockVt *vt; };
typedef struct Ts4IdOwner { u8 pad_00[0x20]; u32 id; u8 pad_24[0x48]; u32 alias[30]; } Ts4IdOwner;
typedef struct Ts4IdRegistry { u8 pad_00[0x30]; Ts4IdOwner *owners[60]; Ts4Lock *lock; u32 count; } Ts4IdRegistry;
static __inline u8 owner_has_alias(Ts4IdOwner *o, u32 id)
{
    u32 *end = o->alias + 30;
    u32 *p = o->alias;
    u8 found = 0;
    for (; end != p; p++) {
        if (*p == 0)
            break;
        if (*p == id) {
            found = 1;
            break;
        }
    }
    return found;
}
Ts4IdOwner *ts4_id_registry_find_88618998(Ts4IdRegistry *r, u32 id)
{
    Ts4Lock *lk = r->lock;
    Ts4IdOwner *res;
    u32 i;
    lk->vt->Lock(lk);
    res = 0;
    for (i = 0; i < r->count; i++) {
        if (id == r->owners[i]->id || owner_has_alias(r->owners[i], id)) {
            res = r->owners[i];
            break;
        }
    }
    lk->vt->Unlock(lk);
    return res;
}
