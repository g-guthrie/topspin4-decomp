/* 0x887D93F0: find the 28-byte record whose key matches *key; if none,
 * append a default record (copy-construct or grow), set its key, then
 * add the key flag to the record. */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct NmoKr_Vec20 { void *first; void *last; void *end; } NmoKr_Vec20;
typedef struct NmoKr_Rec { u32 a; u32 b; u32 c; u32 key; NmoKr_Vec20 items; } NmoKr_Rec;
typedef struct NmoKr_Vec { NmoKr_Rec *first; NmoKr_Rec *last; NmoKr_Rec *end; } NmoKr_Vec;
extern NmoKr_Rec *fn_881BC210(NmoKr_Rec *dst, const NmoKr_Rec *src);
extern void ts4_vector_grow_append_881BB928(NmoKr_Vec *v, NmoKr_Rec *where, const NmoKr_Rec *val);
extern void ts4_rec28_dtor_887D56F0(NmoKr_Rec *r);
extern void ts4_glue_keyflag_add_887D5628(NmoKr_Rec *self, const u32 *key, u8 flag);
static NmoKr_Rec *q5s_nmo32_kr_find(NmoKr_Vec *v, const u32 *key)
{
    NmoKr_Rec *it;
    NmoKr_Rec *last = v->last;
    for (it = v->first; it != last; it++)
        if (*key == it->key)
            return it;
    return 0;
}
void fn_887D93F0(NmoKr_Vec *v, const u32 *key, const u32 *fkey, u8 flag)
{
    NmoKr_Rec *rec = q5s_nmo32_kr_find(v, key);
    if (!rec) {
        NmoKr_Rec tmp;
        NmoKr_Rec *last;
        tmp.items.first = 0;
        tmp.items.last = 0;
        tmp.items.end = 0;
        tmp.a = 0;
        tmp.key = 0;
        tmp.b = 0;
        tmp.c = 0;
        last = v->last;
        if (last != v->end) {
            if (last)
                fn_881BC210(last, &tmp);
            v->last++;
        } else
            ts4_vector_grow_append_881BB928(v, last, &tmp);
        rec = v->last - 1;
        rec->key = *key;
        ts4_rec28_dtor_887D56F0(&tmp);
    }
    ts4_glue_keyflag_add_887D5628(rec, fkey, flag);
}
