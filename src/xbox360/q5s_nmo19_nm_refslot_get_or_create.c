/* Swing_DLL.xex 0x881CECD0 (size 0x64): lazily create the owner's reference slot.
 * If owner->slot (+0x24) is 0, take a node from the pool lbl_88C6C2A0
 * (ts4_node_pool_alloc_8818F1D8), construct it with the RefSlot constructor
 * 0x881C2C38 when the allocation succeeded, store it, and point the slot's
 * +0x10 word back at the owner. Returns owner->slot.
 * Matching notes: the target stores the raw r3 but addresses the slot through a
 * `clrrwi r11,r3,0` copy (a 64-bit to 32-bit truncation). Reproduced by declaring
 * the constructor result as unsigned __int64 (it returns `this` in r3), keeping it
 * in a u64 local, storing `(int)(q5s_nmo19_rs_i64)v` and dereferencing
 * `(Slot *)(unsigned int)v`. `(int)v` stores the truncated copy (1 off);
 * a pointer return or __int64 local gives rldicl or extra moves.
 * Check: tools/fn_check_ltcg.py src/xbox360/q5s_nmo19_nm_refslot_get_or_create.c
 *        ts4_refslot_get_or_create_881CECD0=0x881CECD0 --flags /Oc
 */
#ifdef _MSC_VER
typedef __int64 q5s_nmo19_rs_i64;
typedef unsigned __int64 q5s_nmo19_rs_u64;
typedef unsigned int q5s_nmo19_rs_uptr;
#else
typedef long long q5s_nmo19_rs_i64;
typedef unsigned long long q5s_nmo19_rs_u64;
typedef __UINTPTR_TYPE__ q5s_nmo19_rs_uptr;
#endif
typedef struct Q5sNmo19RsSlot { unsigned int w[4]; void *owner; /* +0x10 */ } Q5sNmo19RsSlot;
typedef struct Q5sNmo19RsOwner { unsigned char pad00[0x24]; int slot; /* +0x24 */ } Q5sNmo19RsOwner;
void *ts4_node_pool_alloc_8818F1D8(void *pool);
extern char lbl_88C6C2A0[];
/* C alias of ??0Q5sNmo17RefSlot@@QAA@XZ (icf_aliases.json); returns this. */
q5s_nmo19_rs_u64 ts4_refslot_ctor_881C2C38(void *mem);

Q5sNmo19RsSlot *ts4_refslot_get_or_create_881CECD0(Q5sNmo19RsOwner *o)
{
    if (o->slot == 0) {
        void *mem = ts4_node_pool_alloc_8818F1D8(lbl_88C6C2A0);
        q5s_nmo19_rs_u64 v = mem ? ts4_refslot_ctor_881C2C38(mem) : 0;
        o->slot = (int)(q5s_nmo19_rs_i64)v;
        ((Q5sNmo19RsSlot *)(q5s_nmo19_rs_uptr)(unsigned int)v)->owner = o;
    }
    return (Q5sNmo19RsSlot *)(q5s_nmo19_rs_uptr)o->slot;
}
