/* q5s_nmo19: swap the per-thread byte at (h->off + slot + 4)[1] (thread slot from
 * ts4_input_thread_slot_data_88883CD0), mapping 1000 (the "default" marker, cf. cl2_e.c) to 0; returns the old byte.
 * The slot address is rebuilt as u32 sums (cl2_e.c form) so the +4 and +1 are not folded. */
typedef unsigned char u8;
typedef unsigned int u32;
#ifdef _MSC_VER
typedef u32 q5s_nmo19_tp_uptr;
#else
typedef unsigned long q5s_nmo19_tp_uptr;
#endif
typedef struct Q5sNmo19TpHd { u8 pad[0x6c]; u32 off; } Q5sNmo19TpHd;
extern void *lbl_88D459B4;
u32 *ts4_input_thread_slot_data_88883CD0(void *g);
int ts4_thread_slot_byte_swap_88199370(Q5sNmo19TpHd *h, int v)
{
    u8 old;
    {
        u32 *g = ts4_input_thread_slot_data_88883CD0(lbl_88D459B4);
        u32 b = (u32)(q5s_nmo19_tp_uptr)(g + 1);
        u8 *q = (u8 *)(q5s_nmo19_tp_uptr)(h->off + b);
        old = q[1];
    }
    if (v == 1000) v = 0;
    {
        u32 *g = ts4_input_thread_slot_data_88883CD0(lbl_88D459B4);
        u32 b = (u32)(q5s_nmo19_tp_uptr)(g + 1);
        u8 *q = (u8 *)(q5s_nmo19_tp_uptr)(h->off + b);
        q[1] = (u8)v;
    }
    return old;
}
