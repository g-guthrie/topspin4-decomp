/* nearmiss: 22 off (LTCG, /Oc), all register naming, same instruction sequence and size 0x12C.
 * 0x887461E8: load-table shutdown: set the stop byte (lbl_88D3EB60+0x6EF5), set the event, wait for the
 * worker thread (self+0x14), close both handles, untrack+close the thread handle (done twice), release every
 * 0x134 entry (88713880), clear the vector, null lbl_88D45A74 and free the vector storage.
 * Blockers (measured):
 *  1. target keeps self in r31 and the entry iterator / lbl_88D42940 high half in r30; this source gives the
 *     reverse. Reading the thread handle through a pointer inside the slot loop (`*ph == e->h`) gives self r31
 *     but then loads the handle into r10 and again into r3 (target: one `lwz r3,0x14(r31)`). Reloading
 *     self->end in the entry loop also gives self r31 but adds a load. A form giving self loop weight while the
 *     handle stays one value is not found (perm_auto 89 candidates, no improvement).
 *  2. entry: target `lis r11; li r10,1` (address before value), ours `lis r10; li r11,1`; and target
 *     `lis r9` for lbl_88D41FDC where ours is `lis r11`. A typed struct global for lbl_88D3EB60 changes nothing. */
#ifndef _MSC_VER
#define __forceinline inline
#endif
typedef unsigned int u32; typedef unsigned char u8;
typedef struct E { char p0[0x134]; } E;
typedef struct Self { E *begin; E *end; u32 cap; char pc[8]; int thread; } Self;
typedef struct Slot { u32 h; u32 v; char pad[0x200]; } Slot;
extern char lbl_88D3EB60[];
extern int lbl_88D42940; extern int lbl_88D41FDC; extern void *lbl_88D45B38; extern Self *lbl_88D45A74;
extern void ts4_if_call_seq_NtSetEvent_8857C1F8(int ev);
extern void ts4_tailcall_fn_88582F30_8857A128(int h, int t);
extern void ts4_if_get_u32_lbl_88C32048_8857A1E0(int h);
extern void ts4_if_get_u32_off110_88713880(E *e);
extern void ts4_vec134_clear_8821FF40(Self *v);
extern void ts4_if_call_seq_fn_881F04B8_886131F0(void *pool, void *p, u32 n);
extern void fn_885651F8(void *p);
static __forceinline void close_tracked(int h)
{
    Slot *e = (Slot *)lbl_88D3EB60;
    do {
        if ((u32)h == e->h) { e->h = 0; e->v = 0; break; }
        e++;
    } while (e != (Slot *)(lbl_88D3EB60 + 0x32c8));
    ts4_if_get_u32_lbl_88C32048_8857A1E0(h);
}
void ts4_rend_load_table_shutdown_887461E8(Self *self)
{
    E *e, *end;
    lbl_88D3EB60[0x6ef5] = 1;
    ts4_if_call_seq_NtSetEvent_8857C1F8(lbl_88D42940);
    ts4_tailcall_fn_88582F30_8857A128(self->thread, -1);
    ts4_if_get_u32_lbl_88C32048_8857A1E0(lbl_88D42940);
    ts4_if_get_u32_lbl_88C32048_8857A1E0(lbl_88D41FDC);
    close_tracked(self->thread);
    for (e = self->begin, end = self->end; e != end; e++) ts4_if_get_u32_off110_88713880(e);
    ts4_vec134_clear_8821FF40(self);
    close_tracked(self->thread);
    {
        E *p = self->begin;
        lbl_88D45A74 = 0;
        if (p) {
            if (lbl_88D45B38) ts4_if_call_seq_fn_881F04B8_886131F0(lbl_88D45B38, p, self->cap);
            else fn_885651F8(p);
        }
    }
}
