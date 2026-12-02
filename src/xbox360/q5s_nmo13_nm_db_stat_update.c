/* nmo13 2026-12-02: record-database stat update (Swing_DLL.xex 0x88840308), sibling of the lookups in
 * q5s_nmo12_nm_db_sub_lookup.c. Finds the record for key, then the stat entry for k1 (or k2) in the record's
 * +0x18 table, bumps its counters by the u8 flags, and on flag c keeps the best score (sentinel id 0xDFA2AFF1
 * means none yet) with its id and extra word. Keys are taken by value and passed by address.
 * The f14 store goes through a pointer (lever N) to keep the target's f14/f1c/f18 store order.
 * Route: LTCG /Oc with flags(/Ob1):src/xbox360/d2a_find_record_by_key_881877A8.c as context. */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo13DbObj { char pad[8]; void *tbl; } Q5sNmo13DbObj;
typedef struct Q5sNmo13DbStat { u32 key; int f4; int f8; int fc; int f10; u32 f14; int f18; u32 f1c; } Q5sNmo13DbStat;
extern char *ts4_find_record_by_key_881AD100(void *tbl, u32 *key);
extern Q5sNmo13DbStat *ts4_find_record_by_key_881AD0A8(void *tbl, u32 *key);

void ts4_db_record_stat_update_88840308(Q5sNmo13DbObj *self, u32 key, u32 k1, u32 k2, u8 a, u8 b, u8 c, u8 d,
                                        int score, u32 id, u32 extra)
{
    char *r = ts4_find_record_by_key_881AD100(self->tbl, &key);
    if (r != 0) {
        char *sub = r + 0x18;
        Q5sNmo13DbStat *e = ts4_find_record_by_key_881AD0A8(sub, &k1);
        if (e == 0) {
            e = ts4_find_record_by_key_881AD0A8(sub, &k2);
            if (e == 0) return;
        }
        if (d) {
            if (a) e->fc++;
            else e->f10++;
        }
        if (b) {
            if (a) { e->f8++; e->f4++; }
            else e->f4++;
        }
        if (c) {
            if (e->f1c == 0xDFA2AFF1 || score >= e->f18) {
                { u32 *p = &e->f14; *p = extra; }
                e->f1c = id;
                e->f18 = score;
            }
        }
    }
}
