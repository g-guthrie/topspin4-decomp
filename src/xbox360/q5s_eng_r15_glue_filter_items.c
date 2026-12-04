/* Q5S eng r15: collect the entries whose condition list passes (0x881BBC78). */
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct Q5sEngGfltEntry { u32 id; } Q5sEngGfltEntry;
typedef struct Q5sEngGfltItem { Q5sEngGfltEntry *entry; } Q5sEngGfltItem;
typedef struct Q5sEngGfltItemVec { Q5sEngGfltItem **first; Q5sEngGfltItem **last; Q5sEngGfltItem **end; } Q5sEngGfltItemVec;
typedef struct Q5sEngGfltOutVec { Q5sEngGfltItem **first; Q5sEngGfltItem **last; Q5sEngGfltItem **end; } Q5sEngGfltOutVec;
typedef struct Q5sEngGfltSelf { u8 pad[0x44]; void *ctx; } Q5sEngGfltSelf;

void ts4_object_finalize(void *p);
u8 ts4_glue_bind_entries_887D07D8(Q5sEngGfltSelf *self, void *conds);
u8 ts4_glue_conds_test_887D0A30(void *conds, void *ctx, Q5sEngGfltEntry *e);
void fn_881705B0(Q5sEngGfltOutVec *v, u32 n);
void ts4_u32_vec_push_back_881898E8(Q5sEngGfltOutVec *v, Q5sEngGfltItem **val);

/* 0x881BBC78 */
int ts4_glue_filter_items_881BBC78(Q5sEngGfltSelf *self, Q5sEngGfltOutVec *out, Q5sEngGfltItemVec *items, void *conds)
{
    ts4_object_finalize(out);
    if (ts4_glue_bind_entries_887D07D8(self, conds)) {
        Q5sEngGfltItem **first = items->first;
        Q5sEngGfltItem **last = items->last;
        Q5sEngGfltItem **it;
        u32 n = 0;
        for (it = first; it != last; ++it) {
            if (ts4_glue_conds_test_887D0A30(conds, self->ctx, (*it)->entry))
                ++n;
        }
        if (n != 0) {
            fn_881705B0(out, n);
            for (it = first; it != last; ++it) {
                Q5sEngGfltItem *p = *it;
                if (ts4_glue_conds_test_887D0A30(conds, self->ctx, p->entry)) {
                    Q5sEngGfltItem *q = p;
                    ts4_u32_vec_push_back_881898E8(out, &q);
                }
            }
        }
    }
    return out->last - out->first;
}
