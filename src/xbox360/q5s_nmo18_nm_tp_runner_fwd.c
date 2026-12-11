/* File object whose I/O is forwarded to a worker-thread runner (4-byte handle at +0x2C) when
 * lbl_88D45974 is set, else done directly on the OS handle at +0x28. Runner calls first make sure the
 * runner system exists (fn_88195368 when lbl_88D3E3A8 is null) and swap the thread-slot word to
 * lbl_88D3E3A4 around the call; with lbl_88D45978 clear they queue a request (out handle, flag local,
 * optional result word), wait on it (fn_88194028) and release the handle.
 *   0x881935D8 close: virtual slot 0x44 when +0x30 is set; else close the runner/handle, clear +0x08,
 *              set handle -1, free the name string at +0x10, invalidate the buffer, free node +0x14.
 *   0x88193840 query: request result / ts4_query_size_8857BF40(handle, 0) / -1.
 *   0x88193748 start: invalidate the buffer (+0x24 int and +0x18 unsigned set to -1), runner call or
 *              virtual slot 0x1C then fn_8857BE98(handle).
 *   0x881934E8 flush: invalidate the buffer, runner flush when the runner exists, else NtFlushBuffersFile.
 *   0x88193438 tell: runner or SetFilePointer(h, 0, 0, FILE_CURRENT); adjusts by the buffer position.
 * Route: LTCG, /Oc. The two -1 stores keep two `li` because the fields differ in signedness; signed
 * (cmpwi) tests use int fields or a (long) cast; the single exit gives the shared restore tail; the node
 * free goes through a pointer helper so its load stays after the buffer stores. */
typedef unsigned int u32;
extern int lbl_88D45974;
extern void *lbl_88D3E3A8;
extern void *lbl_88D3E3A4;
extern int lbl_88D45978;
extern void fn_88195368(void);
extern void *ts4_thread_slot_word_exchange_88198CE0(void *);
extern void ts4_if_get_u32_lbl_88D3E3A4_881960A8(void *out, void *self, u32 *res, int *g, u32 z);
extern void ts4_if_get_u32_lbl_88D3E3A4_88196188(void *out, void *self, u32 a, int *g, u32 z);
extern void ts4_if_get_u32_lbl_88D3E3A4_88195FD0(void *out, void *self, int *g, u32 z);
extern void ts4_if_get_u32_lbl_88D3E3A4_88195D00(void *out, void *self, int *g, u32 z);
extern void fn_88194028(void *);
extern void ts4_if_atomic_interlocked_dec_881876D0(void *);
extern u32 ts4_call_seq_u32_lbl_88D3E3A4_88196D08(void *);
extern void fn_88196D68(void *, u32);
extern void ts4_if_call_seq_u32_lbl_88D3E3A4_88196CA8(void *);
extern void ts4_if_call_seq_u32_lbl_88D3E3A4_88196B30(void *);
extern u32 ts4_if_call_seq_u32_lbl_88D3E3A4_88196660(void *);
extern u32 ts4_query_size_8857BF40(int h, u32);
extern void fn_8857BE98(int h);
extern void ts4_if_call_seq_NtFlushBuffersFile_8857BE58(int h);
extern u32 fn_8857BA40(int h, u32, u32, u32);
extern void ts4_if_get_u32_lbl_88C32048_8857A1E0(int h);
extern void ts4_string_unshare_8819B308(char **s);
extern void ts4_handler_run_node_881992A8(void *a, void *p);
typedef struct Q5sNmo18TfObj Q5sNmo18TfObj;
typedef struct Q5sNmo18TfVt {
    void *m0[7];
    void (*m1c)(Q5sNmo18TfObj *, u32, u32);
    void *m20[9];
    void (*m44)(void **out, Q5sNmo18TfObj *, void **g, u32);
} Q5sNmo18TfVt;
typedef struct Q5sNmo18TfRunner { void *impl; } Q5sNmo18TfRunner;
struct Q5sNmo18TfObj {
    Q5sNmo18TfVt *vt;
    u32 f4;
    int f8;
    u32 fc;
    char *name;
    int f14;
    u32 f18;
    u32 f1c;
    int f20;
    int f24;
    int h;
    Q5sNmo18TfRunner runner;
    unsigned char f30;
};
static __inline void q5s_nmo18_tf_release(void **p)
{
    if (*p != 0) {
        ts4_if_atomic_interlocked_dec_881876D0(*p);
        *p = 0;
    }
}
static __inline void q5s_nmo18_tf_dtor(void **p)
{
    if (*p != 0) ts4_if_atomic_interlocked_dec_881876D0(*p);
}
static __inline void q5s_nmo18_tf_node_free(void **p)
{
    if (*p != 0) ts4_handler_run_node_881992A8(0, *p);
    *p = 0;
}
void ts4_tf_close_881935D8(Q5sNmo18TfObj *self)
{
    if (self->f30 != 0) {
        void *out;
        void *g = 0;
        self->vt->m44(&out, self, &g, 0);
        q5s_nmo18_tf_release(&out);
        q5s_nmo18_tf_dtor(&g);
        return;
    }
    if (self->f8 != 0) {
        if (lbl_88D45974 != 0) {
            Q5sNmo18TfRunner *rn;
            void *saved;
            int t;
            if (lbl_88D3E3A8 == 0) fn_88195368();
            rn = &self->runner;
            saved = ts4_thread_slot_word_exchange_88198CE0(lbl_88D3E3A4);
            t = lbl_88D45978;
            if (t == 0) {
                void *out;
                int g = t;
                ts4_if_get_u32_lbl_88D3E3A4_88195D00(&out, rn, &g, 0);
                fn_88194028(&out);
                if (out != 0) ts4_if_atomic_interlocked_dec_881876D0(out);
            } else {
                ts4_if_call_seq_u32_lbl_88D3E3A4_88196B30(rn->impl);
            }
            ts4_thread_slot_word_exchange_88198CE0(saved);
            q5s_nmo18_tf_release(&rn->impl);
        } else if (self->h != -1) {
            ts4_if_get_u32_lbl_88C32048_8857A1E0(self->h);
        }
    }
    self->f8 = 0;
    self->h = -1;
    ts4_string_unshare_8819B308(&self->name);
    self->f24 = -1;
    self->f18 = 0xFFFFFFFFu;
    q5s_nmo18_tf_node_free((void **)&self->f14);
}
u32 ts4_tf_query_88193840(Q5sNmo18TfObj *self)
{
    if (lbl_88D45974 != 0) {
        Q5sNmo18TfRunner *rn;
        void *saved;
        int t;
        u32 r;
        if (lbl_88D3E3A8 == 0) fn_88195368();
        rn = &self->runner;
        saved = ts4_thread_slot_word_exchange_88198CE0(lbl_88D3E3A4);
        t = lbl_88D45978;
        if (t == 0) {
            void *out;
            int g = t;
            u32 res;
            ts4_if_get_u32_lbl_88D3E3A4_881960A8(&out, rn, &res, &g, 0);
            fn_88194028(&out);
            r = res;
            if (out != 0) ts4_if_atomic_interlocked_dec_881876D0(out);
        } else {
            r = ts4_call_seq_u32_lbl_88D3E3A4_88196D08(rn->impl);
        }
        ts4_thread_slot_word_exchange_88198CE0(saved);
        return r;
    }
    if ((u32)self->h != 0) return ts4_query_size_8857BF40(self->h, 0);
    return (u32)-1;
}
void ts4_tf_start_88193748(Q5sNmo18TfObj *self, u32 a)
{
    self->f24 = -1;
    self->f18 = 0xFFFFFFFFu;
    if (lbl_88D45974 != 0) {
        Q5sNmo18TfRunner *rn;
        void *saved;
        int t;
        if (lbl_88D3E3A8 == 0) fn_88195368();
        rn = &self->runner;
        saved = ts4_thread_slot_word_exchange_88198CE0(lbl_88D3E3A4);
        t = lbl_88D45978;
        if (t == 0) {
            void *out;
            int g = t;
            ts4_if_get_u32_lbl_88D3E3A4_88196188(&out, rn, a, &g, 0);
            fn_88194028(&out);
            if (out != 0) ts4_if_atomic_interlocked_dec_881876D0(out);
        } else {
            fn_88196D68(rn->impl, a);
        }
        ts4_thread_slot_word_exchange_88198CE0(saved);
        return;
    }
    self->vt->m1c(self, a, 0);
    fn_8857BE98(self->h);
}

void ts4_tf_flush_881934E8(Q5sNmo18TfObj *self)
{
    self->f24 = -1;
    self->f18 = 0xFFFFFFFFu;
    if (lbl_88D45974 != 0) {
        Q5sNmo18TfRunner *rn = &self->runner;
        if ((long)rn->impl != 0) {
            void *saved;
            int t;
            if (lbl_88D3E3A8 == 0) fn_88195368();
            saved = ts4_thread_slot_word_exchange_88198CE0(lbl_88D3E3A4);
            t = lbl_88D45978;
            if (t == 0) {
                void *out;
                int g = t;
                ts4_if_get_u32_lbl_88D3E3A4_88195FD0(&out, rn, &g, 0);
                fn_88194028(&out);
                if (out != 0) ts4_if_atomic_interlocked_dec_881876D0(out);
            } else {
                ts4_if_call_seq_u32_lbl_88D3E3A4_88196CA8(rn->impl);
            }
            ts4_thread_slot_word_exchange_88198CE0(saved);
        }
        return;
    }
    if (self->h != -1) ts4_if_call_seq_NtFlushBuffersFile_8857BE58(self->h);
}
int ts4_tf_tell_88193438(Q5sNmo18TfObj *self)
{
    u32 r;
    if (lbl_88D45974 != 0) {
        if (lbl_88D3E3A8 == 0) fn_88195368();
        r = ts4_if_call_seq_u32_lbl_88D3E3A4_88196660(&self->runner);
    } else {
        r = fn_8857BA40(self->h, 0, 0, 1);
    }
    if (r == 0xFFFFFFFFu) return -1;
    if (self->f14 != 0 && self->f24 != -1) r += self->f24 - self->f20;
    return (int)r;
}
