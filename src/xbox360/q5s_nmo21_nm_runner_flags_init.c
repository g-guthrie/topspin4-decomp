/* Runner system flag setup (Swing_DLL.xex 0x881954A8, called by fn_88195368).
 * Swaps the thread slot word to lbl_88D3E3A4, fetches the flag word of the
 * system manager twice via fn_88197070, sets bit 3 and bits 0..24 plus bit 31
 * on the second, bit 25 on the first, then restores the slot word inline.
 * The manager is read into a local in an inline accessor; loading it straight
 * into the call argument drops the two `mr r3` copies. */
typedef unsigned int u32;

typedef struct Q5sNmo21RfFlags { u32 w; } Q5sNmo21RfFlags;
typedef struct Q5sNmo21RfSys { void *vt; void *mgr; } Q5sNmo21RfSys;

extern u32 lbl_88D3E3A4;
extern Q5sNmo21RfSys *lbl_88D3E3A8;
extern u32 lbl_88D459B4;
extern void *ts4_input_thread_slot_data_88883CD0(u32 off);
extern u32 ts4_thread_slot_word_exchange_88198CE0(u32 v);
extern Q5sNmo21RfFlags *fn_88197070(void *mgr);

static __inline u32 *q5s_nmo21_rf_slot(void)
{
    return (u32 *)ts4_input_thread_slot_data_88883CD0(lbl_88D459B4);
}

static __inline void q5s_nmo21_rf_slot_set(u32 v)
{
    u32 *p = q5s_nmo21_rf_slot();
    if (v == 0) {
        v = *q5s_nmo21_rf_slot();
        if (v == 0)
            v = (u32)-1;
    }
    *p = v;
}

static __inline Q5sNmo21RfFlags *q5s_nmo21_rf_get(Q5sNmo21RfSys *s)
{
    void *m = s->mgr;
    return fn_88197070(m);
}

/* 0x881954A8 */
void fn_881954A8(void)
{
    Q5sNmo21RfSys *s = lbl_88D3E3A8;
    u32 old = ts4_thread_slot_word_exchange_88198CE0(lbl_88D3E3A4);
    Q5sNmo21RfFlags *a = q5s_nmo21_rf_get(s);
    Q5sNmo21RfFlags *b = q5s_nmo21_rf_get(s);
    int i;
    b->w |= 8;
    for (i = 0; i < 25; i++)
        b->w |= 1u << i;
    b->w |= 0x80000000;
    a->w |= 0x2000000;
    q5s_nmo21_rf_slot_set(old);
}
