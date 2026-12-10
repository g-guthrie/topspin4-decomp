/* Swing_DLL.xex 0x8818C868: destructor body of a thread-slot bound container owner (cont). Under the owner's
 * thread slot (+4, restored afterwards): tears the container down (0x8818D840), releases the block at +0 and
 * poisons +0x14 with 0xFDFDFDFD; then drops the two ref-counted handles (+0x50, +0x3C), runs the handler node at
 * +0x4C and destroys the handle sub-object at +0x18 (vtable lbl_880DCF20, handle released through 0x8857A1E0). */
typedef unsigned int u32;
struct Q5f1iHandleSub { const void *vt; void *h; };
struct Q5f1iSlotOwner {
    void *block;                 /* +0x00 */
    void *slot;                  /* +0x04 */
    u32 pad08[3];
    u32 poison;                  /* +0x14 */
    struct Q5f1iHandleSub sub;   /* +0x18 */
    u32 pad20[7];
    void *ref3c;                 /* +0x3C */
    u32 pad40[3];
    void *node;                  /* +0x4C */
    void *ref50;                 /* +0x50 */
};
extern const char lbl_880DCF20[];
void *ts4_thread_slot_word_exchange_88198CE0(void *slot);
u32 ts4_container_teardown_8818D840(struct Q5f1iSlotOwner *self);
void ts4_if_call_seq_fn_8818ECC0_8818EDD0(void *block);
void ts4_if_atomic_interlocked_dec_881876D0(void *ref);
void ts4_handler_run_node_881992A8(void *a, void *node);
void ts4_if_get_u32_lbl_88C32048_8857A1E0(void *h);

static void q5f1i_handle_sub_dtor(struct Q5f1iHandleSub *sub)
{
    sub->vt = lbl_880DCF20;
    if (sub->h) {
        ts4_if_get_u32_lbl_88C32048_8857A1E0(sub->h);
        sub->h = 0;
    }
}
static void q5f1i_ref_release(void **ref)
{
    if (*ref) {
        ts4_if_atomic_interlocked_dec_881876D0(*ref);
        *ref = 0;
    }
}
void ts4_slot_owner_dtor_8818C868(struct Q5f1iSlotOwner *self)
{
    void *saved = ts4_thread_slot_word_exchange_88198CE0(self->slot);
    ts4_container_teardown_8818D840(self);
    ts4_if_call_seq_fn_8818ECC0_8818EDD0(self->block);
    self->poison = 0xFDFDFDFD;
    ts4_thread_slot_word_exchange_88198CE0(saved);
    q5f1i_ref_release(&self->ref50);
    if (self->node)
        ts4_handler_run_node_881992A8(0, self->node);
    self->node = 0;
    q5f1i_ref_release(&self->ref3c);
    q5f1i_handle_sub_dtor(&self->sub);
}
