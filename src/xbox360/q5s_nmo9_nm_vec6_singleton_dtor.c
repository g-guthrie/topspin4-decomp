/* Swing_DLL.xex 0x8895FED0 (0xA0): destructor of a singleton (instance pointer lbl_88D4587C, vtable lbl_880D5028)
 * that owns a buffer at +0x84 and six 12-byte vectors at +0x28..+0x64.
 * Reinstalls the vtable, clears the instance pointer, frees +0x84 when set, clears the +0x64 list (0x88161D58) and
 * frees its storage, frees +0x58/+0x4C when set and +0x40/+0x34/+0x28 unconditionally, then runs the base
 * destructor 0x88617D28.
 * Match (nmo9 2026-12-02, LTCG /Oc): first try, each owned pointer freed through an inline helper that takes a
 * pointer to its struct (the 8861F380 lever). */
typedef struct Q5sNmo9DtVec { void *first; void *last; void *end; } Q5sNmo9DtVec;
typedef struct Q5sNmo9DtBuf { void *p; } Q5sNmo9DtBuf;
typedef struct Q5sNmo9DtObj {
    const void *vt;
    char pad4[0x24];
    Q5sNmo9DtVec v28, v34, v40, v4c, v58, v64;
    char pad70[0x14];
    Q5sNmo9DtBuf b84;
} Q5sNmo9DtObj;
extern const char lbl_880D5028[];
extern void *lbl_88D4587C;
extern void ts4_destroy_owned_object(void *p);
extern void ts4_if_call_seq_u32_off4_88161D58(void *list);
extern void ts4_if_call_seq_lbl_880F7EE4_88617D28(void *self);
static void q5s_dt_buf_free(Q5sNmo9DtBuf *b) { if (b->p) ts4_destroy_owned_object(b->p); }
static void q5s_dt_vec_free(Q5sNmo9DtVec *v) { if (v->first) ts4_destroy_owned_object(v->first); }
static void q5s_dt_vec_free_always(Q5sNmo9DtVec *v) { ts4_destroy_owned_object(v->first); }
void ts4_vec6_singleton_dtor_8895FED0(Q5sNmo9DtObj *self)
{
    self->vt = lbl_880D5028;
    lbl_88D4587C = 0;
    q5s_dt_buf_free(&self->b84);
    ts4_if_call_seq_u32_off4_88161D58(&self->v64);
    q5s_dt_vec_free_always(&self->v64);
    q5s_dt_vec_free(&self->v58);
    q5s_dt_vec_free(&self->v4c);
    q5s_dt_vec_free_always(&self->v40);
    q5s_dt_vec_free_always(&self->v34);
    q5s_dt_vec_free_always(&self->v28);
    ts4_if_call_seq_lbl_880F7EE4_88617D28(self);
}
