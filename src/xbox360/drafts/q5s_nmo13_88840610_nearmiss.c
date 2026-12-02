/* nmo13 2026-12-02: db record stat add with cap (Swing_DLL.xex 0x88840610), sibling of ts4_db_record_stat_update_88840308.
 * Looks up the record for key, then its 0xD08AD3EF property; with flag set, adds delta to f4 (capped at 999999), raises
 * the f28 maximum and copies the 0x13335288 property's f4 into f8; otherwise accumulates delta into f30 so that
 * f4 + f30 stays at or under 999999. Returns the capped total.
 * nearmiss: 1 off; blocker: the else branch adds `delta + e->f30` as `add r10,r30,r10` in the target and
 * `add r10,r10,r30` here. Tried: both operand orders, address-taken copies of t, delta and e, `+=` forms.
 * Check: fn_check_ltcg.py <this> fn_88840610=0x88840610 --flags /Oc (no context). */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo13DbObj { char pad[8]; void *tbl; } Q5sNmo13DbObj;
typedef struct Q5sNmo13DbProp { u32 key; int f4; int f8; int fc; int f10; int f14; int f18; int f1c; int f20; int f24; int f28; int f2c; int f30; } Q5sNmo13DbProp;
extern char *ts4_find_record_by_key_881AD100(void *tbl, u32 *key);
extern Q5sNmo13DbProp *ts4_find_record_by_key_88187800(void *tbl, u32 *key);

int fn_88840610(Q5sNmo13DbObj *self, u32 key, int delta, u8 flag)
{
    int res = 0;
    char *r = ts4_find_record_by_key_881AD100(self->tbl, &key);
    if (r != 0) {
        char *sub = r + 0x4c;
        u32 k = 0xD08AD3EF;
        Q5sNmo13DbProp *e = ts4_find_record_by_key_88187800(sub, &k);
        if (flag) {
            int v = e->f4 + delta;
            if (v > 999999) v = 999999;
            e->f4 = v;
            if (v > e->f28) e->f28 = v;
            k = 0x13335288;
            e->f8 = ts4_find_record_by_key_88187800(sub, &k)->f4;
            res = v;
        } else {
            int t = delta + e->f30;
            res = e->f4 + t;
            if (res > 999999) { t -= res - 999999; res = 999999; }
            e->f30 = t;
        }
    }
    return res;
}
