/* Destructor body of a handler-slot owner (Swing_DLL.xex 0x88190200; fk_001.c calls it by its fn_ name).
 * Members, last to first: the slot table at 0xE0 (release every slot, then free the array), the member at 0x8C,
 * a sub-object at 0x64 (derived vtable lbl_880DD020, its cleanup, base vtable lbl_880DD088), the bucket table /
 * node list at 0x24 (clear the buckets, run and reset the list twice), then the handle base (vtable lbl_880DCF20,
 * release the handle at +4, the same shape as cw5_handle_sub_dtor).
 * The second list reset runs the list with a literal 0: an inline that re-reads the (already zeroed) head gives
 * `clrrwi r3,r30,0` where the target has `li r3,0`, and open-coding it moves the stores below the handle load. */
typedef unsigned int u32;

typedef struct Q5sNmo21HtSlot { u32 key; void *node; } Q5sNmo21HtSlot;
typedef struct Q5sNmo21HtSlots { u32 f0; Q5sNmo21HtSlot *slots; u32 count; } Q5sNmo21HtSlots;
typedef struct Q5sNmo21HtList { u32 f0; void *head; } Q5sNmo21HtList;
typedef struct Q5sNmo21HtSub { const void *vt; } Q5sNmo21HtSub;
typedef struct Q5sNmo21HtSelf {
    const void *vt;
    void *res;
    char pad8[0x24 - 0x8];
    Q5sNmo21HtList list;
    char pad2c[0x64 - 0x2c];
    Q5sNmo21HtSub sub;
    char pad68[0x8c - 0x68];
    char m8c[0xe0 - 0x8c];
    Q5sNmo21HtSlots tbl;
} Q5sNmo21HtSelf;

extern const char lbl_880DCF20[], lbl_880DD020[], lbl_880DD088[];
extern void ts4_handler_slots_release_88190040(Q5sNmo21HtSlot *s, u32 n);
extern void ts4_handler_run_node_881992A8(u32 zero, void *ptr);
extern void ts4_slot_owner_dtor_8818C868(void *p);
extern void ts4_if_call_seq_u32_off20_8818B590(Q5sNmo21HtSub *p);
extern void ts4_clear_bucket_table_881902D0(Q5sNmo21HtList *l);
extern void ts4_node_list_run_8818A530(void *n);
extern void ts4_if_get_u32_lbl_88C32048_8857A1E0(void *p);

static __inline void q5s_nmo21_ht_list_clear(Q5sNmo21HtList *l)
{
    ts4_node_list_run_8818A530(l->head);
    l->head = 0;
    l->f0 = 0;
}

static __inline void q5s_nmo21_ht_list_reset(Q5sNmo21HtList *l)
{
    ts4_node_list_run_8818A530(0);
    l->head = 0;
    l->f0 = 0;
}

/* 0x88190200 */
void fn_88190200(Q5sNmo21HtSelf *self)
{
    Q5sNmo21HtSlots *t = &self->tbl;
    if (t->slots) {
        ts4_handler_slots_release_88190040(t->slots, t->count);
        if (t->slots)
            ts4_handler_run_node_881992A8(0, t->slots);
    }
    ts4_slot_owner_dtor_8818C868(self->m8c);
    self->sub.vt = lbl_880DD020;
    ts4_if_call_seq_u32_off20_8818B590(&self->sub);
    self->sub.vt = lbl_880DD088;
    ts4_clear_bucket_table_881902D0(&self->list);
    q5s_nmo21_ht_list_clear(&self->list);
    q5s_nmo21_ht_list_reset(&self->list);
    self->vt = lbl_880DCF20;
    if (self->res) {
        ts4_if_get_u32_lbl_88C32048_8857A1E0(self->res);
        self->res = 0;
    }
}
