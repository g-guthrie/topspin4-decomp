/* 0x881BBD68: glue filter that builds objects for the passing entries.
 * Sibling of ts4_glue_filter_items_881BBC78: clears the output vector, binds the condition list, counts the
 * entries that pass the condition test, reserves that many slots, then for each passing entry asks
 * fn_887DD610(self, entry, count, extra) for an object and pushes the non-null results.
 * Returns the output element count. Route: LTCG, /Oc, with the sibling's callee context. */
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct Q5sNmo18GfEntry { u32 id; } Q5sNmo18GfEntry;
typedef struct Q5sNmo18GfVec { Q5sNmo18GfEntry **first; Q5sNmo18GfEntry **last; Q5sNmo18GfEntry **end; } Q5sNmo18GfVec;
typedef struct Q5sNmo18GfOutVec { void **first; void **last; void **end; } Q5sNmo18GfOutVec;
typedef struct Q5sNmo18GfSelf { u8 pad[0x44]; void *ctx; } Q5sNmo18GfSelf;

void ts4_object_finalize(void *p);
u8 ts4_glue_bind_entries_887D07D8(Q5sNmo18GfSelf *self, void *conds);
u8 ts4_glue_conds_test_887D0A30(void *conds, void *ctx, Q5sNmo18GfEntry *e);
void fn_881705B0(Q5sNmo18GfOutVec *v, u32 n);
void ts4_u32_vec_push_back_881898E8(Q5sNmo18GfOutVec *v, void **val);
void *fn_887DD610(Q5sNmo18GfSelf *self, Q5sNmo18GfEntry *e, u32 n, void *extra);

int ts4_glue_filter_make_881BBD68(Q5sNmo18GfSelf *self, Q5sNmo18GfOutVec *out, Q5sNmo18GfVec *items, void *conds, void *extra)
{
    ts4_object_finalize(out);
    if (ts4_glue_bind_entries_887D07D8(self, conds)) {
        Q5sNmo18GfEntry **first = items->first;
        Q5sNmo18GfEntry **last = items->last;
        Q5sNmo18GfEntry **it;
        u32 n = 0;
        for (it = first; it != last; ++it) {
            if (ts4_glue_conds_test_887D0A30(conds, self->ctx, *it))
                ++n;
        }
        if (n != 0) {
            fn_881705B0(out, n);
            for (it = first; it != last; ++it) {
                Q5sNmo18GfEntry *e = *it;
                if (ts4_glue_conds_test_887D0A30(conds, self->ctx, e)) {
                    void *q = fn_887DD610(self, e, n, extra);
                    if (q != 0)
                        ts4_u32_vec_push_back_881898E8(out, &q);
                }
            }
        }
    }
    return out->last - out->first;
}
