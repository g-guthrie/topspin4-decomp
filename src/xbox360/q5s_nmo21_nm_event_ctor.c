/* Swing_DLL.xex 0x881976E0 (size 0x70): event handle wrapper constructor.
 * Stores the wrapper vtable (lbl_880DD4D4), clears the handle, creates the event
 * (fn_8857B6D8(NULL, manual, FALSE, NULL), the caller's flag passes through in r4)
 * and logs lbl_880DD468 on the lbl_88D463DC channel when creation fails.
 * Matching note: the 0x70 frame only appears under LTCG with the matched varargs
 * log printf (q5s_cont_r13_log_printf.c) as context; plain /Oc gives 0x60.
 * Name kept as fn_881976E0: q5s_nmo20_nm_io_worker_ctor.c and fk2_000.c call it by that name.
 * Check: tools/fn_check_ltcg.py src/xbox360/q5s_nmo21_nm_event_ctor.c fn_881976E0=0x881976E0
 *        --flags /Oc --context src/xbox360/q5s_cont_r13_log_printf.c
 */
typedef unsigned int u32;
extern char lbl_880DD4D4[];
extern const char lbl_880DD468[];
extern char lbl_88D463DC[];
extern void *fn_8857B6D8(void *sa, u32 manual, u32 initial, const char *name);
extern void ts4_log_channel_printf_8818A768(void *ch, const char *fmt, ...);
typedef struct Q5sNmo21EvEvent { void *vt; void *h; } Q5sNmo21EvEvent;
Q5sNmo21EvEvent *fn_881976E0(Q5sNmo21EvEvent *self, u32 manual)
{
    self->vt = lbl_880DD4D4;
    self->h = 0;
    self->h = fn_8857B6D8(0, manual, 0, 0);
    if (self->h == 0)
        ts4_log_channel_printf_8818A768(lbl_88D463DC, lbl_880DD468);
    return self;
}
