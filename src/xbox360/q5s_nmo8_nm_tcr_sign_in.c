/* TCR sign-in waits (frontend-map section 1.3; matched neighbours in src/xbox360/pr2_signin.c).
 * 0x88778CD0 Lua TCR_WaitForSignIn: returns 1 while the "sign-in finished" byte lbl_88C46F42 is 0.
 * 0x888C5618 deferred action behind TCR_AskSignIn: unless the request was cancelled, show the sign-in UI
 *   (panes 2 when tcr+0x28 is set, else 1) and wait until it closes; always set lbl_88C46F42 = 1; if the UI
 *   was shown and the pad record still says not signed in (+0x1A), ask again, else clear its "asking" byte.
 * 0x888DA4B0 TCR_AskSignIn core: search the online state's signed-in list for the pad, store the action key
 *   in tcr+0x6C; signed in -> lbl_88C46F42 = 1; otherwise mark the pad record +0x1B, store user in
 *   tcr+0x24, clear lbl_88C46F42 and queue 0x888C5618 on tcr+0x20 with key (action key or 0x91459AB9).
 * Levers: the flag bytes are volatile (polled across threads), which puts the lis/li pairs of their stores
 *   in the original's registers; the queue key goes as a one-word struct by value (AF).
 *   LTCG route, context pr2_signin.c + pp1_pool_primer.c. Former draft: src/xbox360/drafts/pr2_signin_near.c. */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo8SiPad { u8 pad[0xc]; int pad_index; u8 pad10[0xa]; u8 b1a; u8 b1b; u8 pad1c[0x94]; } Q5sNmo8SiPad;
typedef struct Q5sNmo8SiModList Q5sNmo8SiModList;
typedef struct Q5sNmo8SiEngine { u8 pad[0x234]; Q5sNmo8SiModList *modules; } Q5sNmo8SiEngine;
typedef struct Q5sNmo8SiTcr {
    u8 pad[0x20];
    void *queue;      /* +0x20 */
    u32 user;         /* +0x24 */
    u8 show_all;      /* +0x28 */
    u8 pad29[0x3b];
    u32 action_key;   /* +0x6C */
} Q5sNmo8SiTcr;
typedef struct Q5sNmo8SiReq { u8 pad[4]; u32 f4; u8 pad8[4]; int fc; } Q5sNmo8SiReq;
typedef struct Q5sNmo8SiAction { u8 pad[0xc]; Q5sNmo8SiReq *ctx; u8 pad10[0x18]; int pad_index; } Q5sNmo8SiAction;
typedef struct Q5sNmo8SiEntry { u8 pad[4]; int pad_index; int signed_in; } Q5sNmo8SiEntry;
typedef struct Q5sNmo8SiList { u8 pad[4]; Q5sNmo8SiEntry **begin; Q5sNmo8SiEntry **end; } Q5sNmo8SiList;
typedef struct Q5sNmo8SiOnline { u8 pad[0x1c]; Q5sNmo8SiList *signed_in; } Q5sNmo8SiOnline;
typedef struct Q5sNmo8SiKey { u32 value; } Q5sNmo8SiKey;
extern Q5sNmo8SiEngine *lbl_88D45B1C;
extern Q5sNmo8SiTcr *lbl_88D4593C;
extern Q5sNmo8SiOnline *g_ts4_online_state;
extern volatile u8 lbl_88C46F42;
extern void ts4_tailcall_XamShowSigninUI_8857A688(u32 user, u32 panes);
extern void ts4_wait_system_ui_closed_888C0260(void);
extern Q5sNmo8SiPad *ts4_pad_record_find_88614938(Q5sNmo8SiModList *m, int pad);
extern void fn_886260B8(void *svc, Q5sNmo8SiKey key, int arg, u32 a, u32 b, void (*cb)(void *), u32 c, u32 d);
void ts4_tcr_ask_sign_in_888DA4B0(Q5sNmo8SiTcr *t, int pad, u32 user, u32 key);

static Q5sNmo8SiKey q5s_si_key(u32 v)
{
    Q5sNmo8SiKey k;
    k.value = v;
    return k;
}

u32 ts4_script_tcr_wait_for_sign_in_88778CD0(void *ctx)
{
    u8 done = lbl_88C46F42;
    (void)ctx;
    return done == 0;
}

void ts4_signin_action_run_888C5618(Q5sNmo8SiAction *a)
{
    Q5sNmo8SiTcr *t = lbl_88D4593C;
    u8 shown = 0;
    Q5sNmo8SiReq *c = a->ctx;
    Q5sNmo8SiPad *p;
    if (c->fc == 0 && c->f4 == 0) {
        shown = 1;
        ts4_tailcall_XamShowSigninUI_8857A688(t->user, ((t->show_all == 0) ^ 1) + 1);
        ts4_wait_system_ui_closed_888C0260();
    }
    lbl_88C46F42 = 1;
    p = ts4_pad_record_find_88614938(lbl_88D45B1C->modules, a->pad_index);
    if (shown && !p->b1a) {
        ts4_tcr_ask_sign_in_888DA4B0(t, a->pad_index, t->user, t->action_key);
        return;
    }
    p->b1b = 0;
}

void ts4_tcr_ask_sign_in_888DA4B0(Q5sNmo8SiTcr *t, int pad, u32 user, u32 key)
{
    Q5sNmo8SiList *l = g_ts4_online_state->signed_in;
    Q5sNmo8SiEntry **end = l->end;
    Q5sNmo8SiEntry **it = l->begin;
    int found;
    for (; it != end; it++) {
        if (pad == (*it)->pad_index) {
            found = (*it)->signed_in;
            goto have;
        }
    }
    found = 0;
have:
    t->action_key = key;
    if (found == 0) {
        Q5sNmo8SiPad *p = ts4_pad_record_find_88614938(lbl_88D45B1C->modules, pad);
        p->b1b = 1;
        t->user = user;
        lbl_88C46F42 = 0;
        fn_886260B8(t->queue, q5s_si_key(t->action_key != 0 ? t->action_key : 0x91459AB9u), pad, 2, 0,
                    (void (*)(void *))ts4_signin_action_run_888C5618, 0, 0);
    } else {
        lbl_88C46F42 = 1;
    }
}
