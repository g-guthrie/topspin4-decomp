/* nmo12 2026-12-02: record-database two-level lookups (Swing_DLL.xex 0x888407A0..0x88840AB8).
 * Each one finds the record for key in self->tbl (ts4_find_record_by_key_881AD100), then finds sub in one of
 * the record's nested tables: +0x18 (ts4_find_record_by_key_881AD0A8, null-checked) or +0x4C
 * (ts4_find_record_by_key_88187800, not checked), and returns the record or one of its words.
 * Keys are taken by value and passed by address, as in ts4_db_adjust_entry_88840708 (cx14_core_c.c).
 * Route: LTCG /Oc with flags(/Ob1):src/xbox360/d2a_find_record_by_key_881877A8.c as context. */
typedef unsigned int u32;
typedef struct Q5sNmo12DbObj { char pad[8]; void *tbl; } Q5sNmo12DbObj;
typedef struct Q5sNmo12DbRec { u32 key; u32 f4; u32 f8; u32 fc; u32 f10; u32 f14; u32 f18; u32 f1c; } Q5sNmo12DbRec;
extern char *ts4_find_record_by_key_881AD100(void *tbl, u32 *key);
extern Q5sNmo12DbRec *ts4_find_record_by_key_881AD0A8(void *tbl, u32 *key);
extern Q5sNmo12DbRec *ts4_find_record_by_key_88187800(void *tbl, u32 *key);

#define Q5S_NMO12_DB_SUB18(self, key, sub) \
    ts4_find_record_by_key_881AD0A8(ts4_find_record_by_key_881AD100((self)->tbl, &(key)) + 0x18, &(sub))
#define Q5S_NMO12_DB_SUB4C(self, key, sub) \
    ts4_find_record_by_key_88187800(ts4_find_record_by_key_881AD100((self)->tbl, &(key)) + 0x4c, &(sub))

Q5sNmo12DbRec *ts4_db_find_sub18_888407A0(Q5sNmo12DbObj *self, u32 key, u32 sub)
{
    return Q5S_NMO12_DB_SUB18(self, key, sub);
}

u32 ts4_db_get_sub18_f4_888407E0(Q5sNmo12DbObj *self, u32 key, u32 sub)
{
    Q5sNmo12DbRec *r = Q5S_NMO12_DB_SUB18(self, key, sub);
    if (r) return r->f4;
    return 0;
}

u32 ts4_db_get_sub18_f10_88840840(Q5sNmo12DbObj *self, u32 key, u32 sub)
{
    Q5sNmo12DbRec *r = Q5S_NMO12_DB_SUB18(self, key, sub);
    if (r) return r->f10;
    return 0;
}

u32 ts4_db_get_sub18_fc_888408A0(Q5sNmo12DbObj *self, u32 key, u32 sub)
{
    Q5sNmo12DbRec *r = Q5S_NMO12_DB_SUB18(self, key, sub);
    if (r) return r->fc;
    return 0;
}

u32 ts4_db_get_sub18_f8_88840900(Q5sNmo12DbObj *self, u32 key, u32 sub)
{
    Q5sNmo12DbRec *r = Q5S_NMO12_DB_SUB18(self, key, sub);
    if (r) return r->f8;
    return 0;
}

u32 ts4_db_get_sub4c_f4_88840A38(Q5sNmo12DbObj *self, u32 key, u32 sub)
{
    return Q5S_NMO12_DB_SUB4C(self, key, sub)->f4;
}

u32 ts4_db_get_sub4c_f1c_88840A78(Q5sNmo12DbObj *self, u32 key, u32 sub)
{
    return Q5S_NMO12_DB_SUB4C(self, key, sub)->f1c;
}

u32 ts4_db_get_sub4c_f10_88840AB8(Q5sNmo12DbObj *self, u32 key, u32 sub)
{
    return Q5S_NMO12_DB_SUB4C(self, key, sub)->f10;
}
