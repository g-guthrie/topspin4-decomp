/* q5s nmo30: 0x887B5F70. Marks the slot's state hash (0xDFA2AFF1 then 0xA0BDE62E; the first store is
 * kept by the target), then, while the manager exists, polls up to 24 times for the manager's current
 * entry (id +0xd1c, key +0xd14) to equal the slot's (id +0x20, key +0x24), refreshing the slot each try
 * with a flag telling whether the manager key is 0xF202BB09. If never seen, the state becomes 0x9C1C9375.
 * The key compare reads o->key first through an address-taken copy (lever A) to get the target's
 * load order and `cmplw mgr_key, slot_key`. */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo30SyncMgr {
    char pad0[0xd14];
    u32 key;                     /* +0xd14 */
    char pad1[4];
    int id;                      /* +0xd1c */
} Q5sNmo30SyncMgr;
typedef struct Q5sNmo30SyncRoot { char pad0[0x24]; Q5sNmo30SyncMgr *mgr; /* +0x24 */ } Q5sNmo30SyncRoot;
extern Q5sNmo30SyncRoot *lbl_88D459E8;
typedef struct Q5sNmo30SyncSlot {
    char pad0[0x18];
    u32 state;                   /* +0x18 */
    char pad1[4];
    int id;                      /* +0x20 */
    u32 key;                     /* +0x24 */
} Q5sNmo30SyncSlot;
u32 fn_887AE1A0(Q5sNmo30SyncSlot *o);
u32 ts4_if_call_seq_lbl_88D459E8_887B5EB0(Q5sNmo30SyncSlot *o, u8 on);

void ts4_slot_sync_profile_887B5F70(Q5sNmo30SyncSlot *o)
{
    u8 found = 0;
    *(volatile u32 *)&o->state = 0xDFA2AFF1;
    o->state = 0xA0BDE62E;
    if (lbl_88D459E8) {
        Q5sNmo30SyncMgr *m = lbl_88D459E8->mgr;
        int i;
        u32 k;
        u32 *pk = &k;
        fn_887AE1A0(o);
        for (i = 1; i <= 24; i++) {
            if (m->id == o->id && (*pk = o->key, m->key == k)) {
                found = 1;
                break;
            }
            ts4_if_call_seq_lbl_88D459E8_887B5EB0(o, m->key == 0xF202BB09);
        }
    }
    if (!found)
        o->state = 0x9C1C9375;
}
