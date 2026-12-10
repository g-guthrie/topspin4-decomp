/* Top Spin 4 (Xbox 360, Swing_DLL.xex) - pub: session event post.
 * Byte-matched with tools/fn_check.py (/Oc). Replaces the equivalence-tier copy
 * ts4_session_post_pair_888E5190 in eq_q5a_gameplay_small_i.c. */
typedef unsigned int u32;

typedef struct Q5f2lSessCtx { char pad[0x1c]; void *events; } Q5f2lSessCtx;
extern Q5f2lSessCtx *g_ts4_session_context;
extern void *g_ts4_session_state;
extern void fn_8893E280(void *events, const u32 *key);
extern void *ts4_create_linked_object_881542F8(void *state, u32 hash);
extern void ts4_guarded_update_88151560(void *state, void *obj);

/* Two separate inline accessors: the second read of +0x1c through the global is the
 * `clrrwi r3,r10,0` copy plus the repeated null test of the original. */
static __inline int q5f2l_has_events(void)
{
    Q5f2lSessCtx *c = g_ts4_session_context;
    return c && c->events;
}
static __inline void *q5f2l_events(void) { return g_ts4_session_context->events; }

/* Swing_DLL.xex 0x888E5190: when the session context has an event target (+0x1c), post event
 * 0x60905E80 to it (8893E280), then create and submit linked objects 0xD98C63D3 and 0xC7B1B848
 * on the session state. */
void ts4_session_post_pair_888E5190(void)
{
    if (q5f2l_has_events()) {
        void *ev = q5f2l_events();
        if (ev) {
            u32 key = 0x60905E80u;
            fn_8893E280(ev, &key);
        }
        ts4_guarded_update_88151560(g_ts4_session_state,
            ts4_create_linked_object_881542F8(g_ts4_session_state, 0xD98C63D3u));
        ts4_guarded_update_88151560(g_ts4_session_state,
            ts4_create_linked_object_881542F8(g_ts4_session_state, 0xC7B1B848u));
    }
}
