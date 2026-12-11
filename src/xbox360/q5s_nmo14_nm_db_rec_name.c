/* nmo14 2026-12-02: game-flow database name properties (Swing_DLL.xex 0x88844688).
 *   0x88844688: looks up the record for self's key (+0x58) in the global flow database's +0x48 table, takes its
 *   self-relative name string (+0xC, -1 = none: the empty literal lbl_880C1320), hashes it with the two-literal
 *   name builder and stores the hash in self's 0xB4C79EF9 property.
 * Lever: the self-relative string read through an inline helper on a pointer to the offset field gives the
 * target's `addi r11,r3,0xc` before the compare (reading the offset from the record directly is 5 off).
 * Route: LTCG /Oc, no context. */
typedef unsigned int u32;
typedef struct Q5sNmo14NmGlob { char pad[0x28]; char *db; } Q5sNmo14NmGlob;
typedef struct Q5sNmo14NmRel { int off; } Q5sNmo14NmRel;
typedef struct Q5sNmo14NmRec { char pad[0xc]; Q5sNmo14NmRel name; } Q5sNmo14NmRec;
typedef struct Q5sNmo14NmObj { char pad[0x58]; u32 key; } Q5sNmo14NmObj;
extern Q5sNmo14NmGlob *lbl_88D459E8;
extern const char lbl_880C1320[];
extern Q5sNmo14NmRec *ts4_find_record_by_key_881ACE10(void *t, const u32 *key);
extern int *ts4_build_name_from_two_literals_88838F48(int *out, const char *suffix);
extern void ts4_set_rec_value_88840F30(void *self, u32 key, u32 value);

static __inline const char *q5s_nmo14_rel_str(Q5sNmo14NmRel *r, const char *def)
{
    return r->off != -1 ? (const char *)r + r->off : def;
}

void ts4_db_set_name_hash_88844688(Q5sNmo14NmObj *self)
{
    Q5sNmo14NmRec *r = ts4_find_record_by_key_881ACE10(lbl_88D459E8->db + 0x48, &self->key);
    if (r != 0) {
        int h;
        const char *s = q5s_nmo14_rel_str(&r->name, lbl_880C1320);
        ts4_build_name_from_two_literals_88838F48(&h, s);
        ts4_set_rec_value_88840F30(self, 0xB4C79EF9, h);
    }
}
