/* Q5S eng r15: walk a vector of 16-byte id records, formatting each id into the shared scratch string (ts4_format_value_scratch_88606450, inlined) and looking it up again with an empty result test that keeps the find loop. LTCG route, /Oc. */
typedef unsigned int u32;
typedef struct Q5sEngIdvRec { u32 a; u32 b; u32 id; u32 d; } Q5sEngIdvRec;
typedef struct Q5sEngIdvVec { Q5sEngIdvRec *first; Q5sEngIdvRec *last; } Q5sEngIdvVec;
char *ts4_format_value_scratch_88606450(u32 value);

static __inline Q5sEngIdvRec *q5s_eng_idv_find(Q5sEngIdvRec *f, Q5sEngIdvRec *l, u32 id)
{
    for (; f != l; ++f)
        if (f->id == id) break;
    return f;
}

/* 0x8826B510 */
void ts4_id_vector_check_8826B510(Q5sEngIdvVec *v)
{
    u32 i;
    for (i = 0; i < (u32)(v->last - v->first); i++) {
        Q5sEngIdvRec r = v->first[i];
        ts4_format_value_scratch_88606450(r.id);
        if (q5s_eng_idv_find(v->first, v->last, r.id) != v->last) {
        }
    }
}
