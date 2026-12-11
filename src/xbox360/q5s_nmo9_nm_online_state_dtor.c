/* Swing_DLL.xex 0x88936F98 (0x74): destructor of the online-state singleton (vtable lbl_880D5C60).
 * Reinstalls the vtable, clears the instance pointer g_ts4_online_state, releases the handle at +0x1C through
 * g_ts4_session_context->vt[0x60/4] and clears it, then runs the base destructor 0x88617D28.
 * Match (nmo9 2026-12-02, LTCG /Oc): first try, plain C. */
typedef unsigned int u32;
typedef struct Q5sNmo9OsSess Q5sNmo9OsSess;
typedef struct Q5sNmo9OsSessVt { void *slot[24]; void (*release)(Q5sNmo9OsSess *s, void *h); } Q5sNmo9OsSessVt;
struct Q5sNmo9OsSess { Q5sNmo9OsSessVt *vt; };
typedef struct Q5sNmo9OsObj { const void *vt; char pad4[0x18]; void *h1c; } Q5sNmo9OsObj;
extern const char lbl_880D5C60[];
extern void *g_ts4_online_state;
extern Q5sNmo9OsSess *g_ts4_session_context;
extern void ts4_if_call_seq_lbl_880F7EE4_88617D28(void *self);
void ts4_online_state_dtor_88936F98(Q5sNmo9OsObj *self)
{
    self->vt = lbl_880D5C60;
    g_ts4_online_state = 0;
    if (self->h1c) {
        g_ts4_session_context->vt->release(g_ts4_session_context, self->h1c);
        self->h1c = 0;
    }
    ts4_if_call_seq_lbl_880F7EE4_88617D28(self);
}
