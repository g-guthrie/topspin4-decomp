/* 0x881C5628: delete an owned bucket table (+0) and reset the owner pointer.
 * Inline table destructor: run and reset the node lists at +0x4C and +0x38,
 * clear the buckets, run and reset the main list twice (clear, then the
 * list destructor with the head already known to be 0), then free through
 * handler 0. Same inline shape as q5s_nmo21_nm_slot_owner_dtor.c. LTCG, /Oc. */
typedef unsigned int u32;
typedef struct Q5sNmo22TdList { u32 f0; void *head; } Q5sNmo22TdList;
typedef struct Q5sNmo22TdTable {
    Q5sNmo22TdList list;      /* +0x00 */
    char pad8[0x38 - 0x8];
    Q5sNmo22TdList l38;       /* +0x38 */
    char pad40[0x4c - 0x40];
    Q5sNmo22TdList l4c;       /* +0x4c */
} Q5sNmo22TdTable;
typedef struct Q5sNmo22TdOwner { Q5sNmo22TdTable *t; } Q5sNmo22TdOwner;

extern void ts4_handler_run_node_881992A8(u32 zero, void *ptr);
extern void ts4_clear_bucket_table_881C5878(Q5sNmo22TdTable *t);
extern void ts4_node_list_run_8818A530(void *n);

static __inline void q5s_nmo22_td_list_clear(Q5sNmo22TdList *l)
{
    ts4_node_list_run_8818A530(l->head);
    l->head = 0;
    l->f0 = 0;
}

static __inline void q5s_nmo22_td_list_reset(Q5sNmo22TdList *l)
{
    ts4_node_list_run_8818A530(0);
    l->head = 0;
    l->f0 = 0;
}

void ts4_table_owner_delete_881C5628(Q5sNmo22TdOwner *self)
{
    Q5sNmo22TdTable *t = self->t;
    if (t) {
        q5s_nmo22_td_list_clear(&t->l4c);
        q5s_nmo22_td_list_clear(&t->l38);
        ts4_clear_bucket_table_881C5878(t);
        q5s_nmo22_td_list_clear(&t->list);
        q5s_nmo22_td_list_reset(&t->list);
        ts4_handler_run_node_881992A8(0, t);
    }
    self->t = 0;
}
