/* 0x8883EA70: look up a db record by key in owner->tbl (falling back to the
 * default key 0x057B4AD8 when absent) and return its self-relative name
 * string, or the empty literal lbl_880C1320 when the offset is -1.
 * Route: LTCG, /Oc, no context. */
typedef unsigned int u32;
typedef struct Q5sNmo14NsRel { int off; } Q5sNmo14NsRel;
typedef struct Q5sNmo14NsRec { char pad[8]; Q5sNmo14NsRel name; } Q5sNmo14NsRec;
typedef struct Q5sNmo14NsOwner { char pad[8]; void *tbl; } Q5sNmo14NsOwner;
extern Q5sNmo14NsRec *ts4_find_record_by_key_881ACBA8(void *t, const u32 *key);
extern const char lbl_880C1320[];

static __inline const char *q5s_nmo14_ns_rel_str(Q5sNmo14NsRel *r, const char *def)
{
    return r->off != -1 ? (const char *)r + r->off : def;
}

const char *ts4_db_name_str_or_default_8883EA70(Q5sNmo14NsOwner *o, u32 key)
{
    void *t = o->tbl;
    Q5sNmo14NsRec *r = ts4_find_record_by_key_881ACBA8(t, &key);
    if (r == 0) {
        u32 def = 0x057B4AD8;
        r = ts4_find_record_by_key_881ACBA8(t, &def);
    }
    return q5s_nmo14_ns_rel_str(&r->name, lbl_880C1320);
}
