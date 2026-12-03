/* 0x887BCC40: set the item a view shows (q5s_nmo28). With a non-null tag the request is parked: the item
 * reference goes to +0x32C (counted assign), the flag to +0x330 and the tag to +0x328. Otherwise, holding a
 * temporary reference to the view's current item (host +0x1B0 -> +0x6C -> +0x50): a null item hides the
 * current one (vt +0x48 with 0), clears +0x1B8 and sets the view text to ""; a different item is stored at
 * +0x1B8 (raw) and its text (+0x60) is passed to fn_882020D0 with `now != 0`. Returns 1.
 * Route: ltcg, /Oc. Levers: the parked case goes last (`if (!tag) {...; return 1;}`); the null test reads
 * `*ref` directly and the item is copied to a local only inside the "different" branch (a local read
 * before the test swaps self and the item between r30 and r31). */
#include "fam4_refstr.h"
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo28MsRef Q5sNmo28MsRef;
typedef struct Q5sNmo28MsRefVt { void *m[18]; void (*show)(Q5sNmo28MsRef *r, int on); /* +0x48 */ } Q5sNmo28MsRefVt;
struct Q5sNmo28MsRef { Q5sNmo28MsRefVt *vt; long refs; u8 pad[0x58]; u8 text[4]; /* +0x60 */ };
typedef struct Q5sNmo28MsView { u8 pad[0x50]; Q5sNmo28MsRef *cur; } Q5sNmo28MsView;
typedef struct Q5sNmo28MsHost { u8 pad[0x6c]; Q5sNmo28MsView *view; } Q5sNmo28MsHost;
typedef struct Q5sNmo28MsSelf {
    u8 pad[0x1b0];
    Q5sNmo28MsHost *host;     /* +0x1b0 */
    u8 pad2[4];
    Q5sNmo28MsRef *shown;     /* +0x1b8 */
    u8 pad3[0x16c];
    void *pending_tag;        /* +0x328 */
    Q5sNmo28MsRef *pending;   /* +0x32c */
    u8 pending_flag;          /* +0x330 */
} Q5sNmo28MsSelf;
extern const char lbl_880C1320[];
extern void ts4_assign_text_from_c_string(char **s, const char *text);
extern void ts4_call_seq_u32_off0_8819AD80(char **s);
extern long ts4_if_atomic_interlocked_dec_881876D0(void *h);
extern void ts4_counted_ptr_assign_881C38D0(Q5sNmo28MsRef **dst, Q5sNmo28MsRef **src);
extern void fn_882020D0(Q5sNmo28MsView *view, void *text, int flag);

/* 0x887BCC40 */
int ts4_view_set_shown_item_887BCC40(Q5sNmo28MsSelf *self, Q5sNmo28MsRef **ref, u8 flag, void *tag, u8 now)
{
    Q5sNmo28MsRef *cur;
    Q5sNmo28MsRef *r;
    if (!tag) {
        cur = self->host->view->cur;
        if (cur)
            _InterlockedIncrement(&cur->refs);
        if ((int)(unsigned long)*ref == 0) {
            char *t;
            if (cur)
                cur->vt->show(cur, 0);
            self->shown = 0;
            ts4_assign_text_from_c_string(&t, lbl_880C1320);
            fn_882020D0(self->host->view, &t, 0);
            ts4_call_seq_u32_off0_8819AD80(&t);
        } else if (cur != *ref) {
            r = *ref;
            _InterlockedIncrement(&r->refs);
            self->shown = r;
            fn_882020D0(self->host->view, r->text, now != 0);
            ts4_if_atomic_interlocked_dec_881876D0(r);
        }
        if (cur)
            ts4_if_atomic_interlocked_dec_881876D0(cur);
        return 1;
    }

    ts4_counted_ptr_assign_881C38D0(&self->pending, ref);
    self->pending_flag = flag;
    self->pending_tag = tag;
    return 1;
}
