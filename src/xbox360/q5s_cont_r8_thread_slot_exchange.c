/* Swap the per-thread slot word at lbl_88D459B4: store v (0 restores the current value, or -1 when that is 0);
 * returns the previous value (cont, r8). */
typedef unsigned int u32;
extern u32 lbl_88D459B4;
void *ts4_input_thread_slot_data_88883CD0(u32 off);

static __inline u32 *thread_slot_word(void)
{
    return (u32 *)ts4_input_thread_slot_data_88883CD0(lbl_88D459B4);
}

/* 0x88198CE0 */
u32 ts4_thread_slot_word_exchange_88198CE0(u32 v)
{
    u32 *p = thread_slot_word();
    u32 old = *p;
    if (v == 0) {
        v = *thread_slot_word();
        if (v == 0)
            v = (u32)-1;
    }
    *p = v;
    return old;
}
