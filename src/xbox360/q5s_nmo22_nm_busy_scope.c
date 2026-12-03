/* 0x8818F298: scope guard ctor. Resolve the current handler from the thread slot (lbl_88D459B4: -1 or 0 means
 * the default handler from ts4_if_call_seq_u32_lbl_88D3E3B4_8818A0F8), store it at +0, then save the busy byte of
 * the handler's per-thread record (slot data + 4 + handler->+0x6C, byte +1) at +4 and set it to 1.
 * fk4_000.c calls it as fn_8818F298, so the name is kept. Lever: the record base is a separate `u8 *` local
 * (slot->data), indexed by the offset; folding +4 into the record offset gives lbz 5(...) (13 off). LTCG, /Oc. */
typedef unsigned int u32;
typedef unsigned char u8;
#ifdef _MSC_VER
typedef unsigned int Q5sNmo22TsUptr;
#else
typedef unsigned long Q5sNmo22TsUptr;
#endif
extern u32 lbl_88D459B4;
typedef struct Q5sNmo22TsRec { u8 f0; u8 busy; } Q5sNmo22TsRec;
typedef struct Q5sNmo22TsSlot { int handler; u8 data[4]; } Q5sNmo22TsSlot;
Q5sNmo22TsSlot *ts4_input_thread_slot_data_88883CD0(u32 off);
typedef struct Q5sNmo22TsHandler { u8 pad[0x6c]; int rec_off; } Q5sNmo22TsHandler;
Q5sNmo22TsHandler *ts4_if_call_seq_u32_lbl_88D3E3B4_8818A0F8(void);
typedef struct Q5sNmo22TsScope { Q5sNmo22TsHandler *h; u32 saved; } Q5sNmo22TsScope;
static __inline Q5sNmo22TsRec *q5s_nmo22_ts_rec(Q5sNmo22TsHandler *h)
{
    u8 *base = ts4_input_thread_slot_data_88883CD0(lbl_88D459B4)->data;
    return (Q5sNmo22TsRec *)&base[h->rec_off];
}
Q5sNmo22TsScope *fn_8818F298(Q5sNmo22TsScope *self)
{
    Q5sNmo22TsHandler *h;
    int v;
    u32 old;
    self->h = 0;
    v = ts4_input_thread_slot_data_88883CD0(lbl_88D459B4)->handler;
    h = (v == -1 || (u32)v == 0) ? ts4_if_call_seq_u32_lbl_88D3E3B4_8818A0F8() : (Q5sNmo22TsHandler *)(Q5sNmo22TsUptr)(u32)v;
    self->h = h;
    old = q5s_nmo22_ts_rec(h)->busy;
    q5s_nmo22_ts_rec(h)->busy = 1;
    self->saved = old;
    return self;
}
