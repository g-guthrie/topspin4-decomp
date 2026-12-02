/* nmo 2026-12-02: dead `mr r11,r4` stays in every form: val before/after last, split decl/assign, val in a comma before the call, int val, struct-wrapped val (Q5W v), a cached &id pointer, f = find() local, `v->end != last`, reversed compare, early-return guard, flags [] as well as /Oc, LTCG route, and C++ push_back(const unsigned&) inline (reloads id: 0x94). `v->last = last + 1` gives the right size (0x80) but keeps the mr and drops the reload of v->last (16 off). */
/* nearmiss: 1 off; plain /Oc: extra dead `mr r11,r4` copy of the address-taken parameter id (size 0x84 against 0x80). A local copy removes the mr but grows the frame to 0x80 (6 off). Known open "dead mr copies" item; sister 0x88865028 matched plain in fam5_nm_000.c. */
typedef struct TS4GlueU32Vec { unsigned int *first; unsigned int *last; unsigned int *end; } TS4GlueU32Vec;
const unsigned int *fn_881ABC10(const unsigned int *first, const unsigned int *last, const unsigned int *val);
void ts4_vector_realloc_insert_88263908(void *vec, void *where, const void *item, int count, int flag);

/* Append id to the vector unless it is already present. */
void ts4_glue_u32vec_add_unique_88865F70(TS4GlueU32Vec *v, unsigned int id)
{
    unsigned int *last = v->last;
    unsigned int val = id;
    if (fn_881ABC10(v->first, last, &id) == last) {
        if (last != v->end) {
            if (last) *last = val;
            v->last++;
        } else
            ts4_vector_realloc_insert_88263908(v, last, &id, 1, 1);
    }
}
