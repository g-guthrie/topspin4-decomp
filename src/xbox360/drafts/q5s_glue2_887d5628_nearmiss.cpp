/* nmo4 2026-12-02: MATCHED in src/xbox360/q5s_nmo4_nm_keyflag_add.cpp (LTCG /Oc: cached last, memcpy(&last[-1].key, key, 4) then the flag store; lever D); this draft can go. */
/* nearmiss: 2 off; tail stores swapped: target emits stw key (-0x10) before stb flag (-0x4) off one reload of last; with a cached back pointer cl schedules the independent stb first, and a direct last[-1] form reloads last twice. perm_auto: 359 candidates on the reload form, best 4 off (baseline). */
struct TS4GlueKeyFlag14 {
    unsigned int f0;
    unsigned int key;  /* +0x4 */
    unsigned int f8;
    unsigned int fc;
    unsigned char flag; /* +0x10 */
    TS4GlueKeyFlag14() : f0(0), key(0), f8(0), fc(0), flag(0) {}
};
struct TS4GlueKeyFlagVec {
    TS4GlueKeyFlag14 *first;
    TS4GlueKeyFlag14 *last;
    TS4GlueKeyFlag14 *end;
};
extern "C" void ts4_vector_grow_append_8827A650(TS4GlueKeyFlagVec *v, TS4GlueKeyFlag14 *where, const TS4GlueKeyFlag14 *val);
static inline void ts4_glue_keyflag_push(TS4GlueKeyFlagVec *v, const TS4GlueKeyFlag14 &e)
{
    if (v->last != v->end) {
        if (v->last)
            *v->last = e;
        v->last++;
    } else {
        ts4_vector_grow_append_8827A650(v, v->last, &e);
    }
}
struct TS4GlueKeyFlagOwner {
    unsigned char pad0[0x10];
    TS4GlueKeyFlagVec items; /* +0x10 */
};
extern "C" void ts4_glue_keyflag_add_887D5628(TS4GlueKeyFlagOwner *self, const unsigned int *key, unsigned char flag)
{
    TS4GlueKeyFlag14 *it;
    for (it = self->items.first; it != self->items.last; ++it)
        if (*key == it->key)
            return;
    ts4_glue_keyflag_push(&self->items, TS4GlueKeyFlag14());
    TS4GlueKeyFlag14 *back = self->items.last - 1;
    back->key = *key;
    back->flag = flag;
}
