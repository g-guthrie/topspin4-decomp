/* 0x8884B120 fill entry info (key, name, name hash, id, id-name hash); id is a 4-byte struct passed by value and re-read from out (nmo15) */
typedef unsigned int u32;
typedef struct Q5sNmo15BiId { u32 v; } Q5sNmo15BiId;
typedef struct Q5sNmo15BiRel { int off; } Q5sNmo15BiRel;
typedef struct Q5sNmo15BiEnt { char pad[0x10]; Q5sNmo15BiId id; char pad14[0xe8 - 0x14]; Q5sNmo15BiRel name; } Q5sNmo15BiEnt;
typedef struct Q5sNmo15BiOwner { char pad[8]; void *names; } Q5sNmo15BiOwner;
typedef struct Q5sNmo15BiInfo { u32 key; int hash; const char *name; Q5sNmo15BiId id; int idhash; } Q5sNmo15BiInfo;
extern Q5sNmo15BiEnt *fn_88848BB0(u32 key);
extern const char lbl_880C1320[];
extern int *ts4_build_name_from_two_literals_8883AD10(int *out, const char *suffix);
extern int *ts4_build_name_from_literal_8883B078(int *out, const char *suffix);
extern const char *ts4_db_name_str_or_default_8883EA70(void *o, Q5sNmo15BiId key);

static __inline const char *q5s_nmo15_bi_rel_str(Q5sNmo15BiRel *r, const char *def)
{
    return r->off != -1 ? (const char *)r + r->off : def;
}

void ts4_db_fill_entry_info_8884B120(Q5sNmo15BiOwner *self, Q5sNmo15BiInfo *out, u32 key)
{
    Q5sNmo15BiEnt *e;
    int h;
    out->key = key;
    e = fn_88848BB0(key);
    out->name = q5s_nmo15_bi_rel_str(&e->name, lbl_880C1320);
    out->hash = *ts4_build_name_from_two_literals_8883AD10(&h, out->name);
    out->id = e->id;
    out->idhash = *ts4_build_name_from_literal_8883B078(&h, ts4_db_name_str_or_default_8883EA70(self->names, out->id));
}
