/*
 * 0x887B62B8: for each record index i (u8, signed compare against the int count at +0xa8) read the
 * entry state byte (fn_887788F0) and the record flags (+0xbc of ts4_find_record_887794D0). Records with
 * flag 0x4 or 0x10 go to fn_887B6190 when force or state is set; records with flag 0x2 or 0x8 go to
 * ts4_record_mark_dirty_887B6240 when force is set or state is clear. Keeps its fn_ name: cx38_b.c
 * calls it as fn_887B62B8.
 * Checked: python3 tools/fn_check_ltcg.py src/xbox360/q5s_nmo29_nm_record_refresh.c
 *          fn_887B62B8=0x887B62B8 --flags /Oc
 *          --context flags(/Ob1):src/xbox360/me_ts4_find_entry_byte_by_key_887788F0.c
 *          --context flags(/Ob1):src/xbox360/d5m_find_record_by_id_887794D0.c
 *          --context flags(/Ob1):src/xbox360/q5s_nmo29_nm_record_mark_dirty.c   -> MATCH (ltcg)
 * Shape: the target keeps i in r4 and the state in r5 across the calls (the callees leave them alone),
 * which needs the callees' sources in the link under /Ob1. The flags word is int (cmpwi) and force is
 * passed on unextended, so the callees take it as u8.
 */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo29RdRec { u8 pad0[0xbc]; int flags; } Q5sNmo29RdRec;
typedef struct Q5sNmo29RdSelf { u8 pad0[0xa8]; int count; } Q5sNmo29RdSelf;
extern u8 fn_887788F0(Q5sNmo29RdSelf *self, u8 key);
extern Q5sNmo29RdRec *ts4_find_record_887794D0(Q5sNmo29RdSelf *self, u8 id);
extern void ts4_record_mark_dirty_887B6240(Q5sNmo29RdSelf *self, u8 id, u8 arg);
extern void fn_887B6190(Q5sNmo29RdSelf *self, u8 id, u8 arg);

void fn_887B62B8(Q5sNmo29RdSelf *self, u8 force)
{
    u8 i;
    for (i = 0; i < self->count; i++) {
        u8 state = fn_887788F0(self, i);
        int flags = ts4_find_record_887794D0(self, i)->flags;
        if ((flags & 4) || (flags & 0x10)) {
            if (force || state)
                fn_887B6190(self, i, force);
        } else if ((flags & 2) || (flags & 8)) {
            if (force || !state)
                ts4_record_mark_dirty_887B6240(self, i, force);
        }
    }
}
