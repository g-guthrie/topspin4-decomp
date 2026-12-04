/* Swing_DLL.xex 0x8893B3E0-0x8893B4E0: destructor of an object (vtable lbl_880D5B40) holding an
 * engine-heap vector of session keys at +4: runs the +0x1c cleanup when set, drops every key
 * through the session context (vtable slot +0x68), clears the vector (inline erase via the
 * fn_88562DC0 copy helper), releases key +0x18 (slot +0x3c), heap-frees the vector and stores
 * the base shell vtable lbl_880D19F0.
 * Matched (nmo10): LTCG /Oc, context pp1_pool_primer.c. Vector bounds per the "end through the
 * owner, begin through the vector local" recipe; the second session-context read goes through a
 * volatile view so it stays below the vector end store. */
typedef unsigned int u32;
#ifdef _MSC_VER
#define INL static __forceinline
#define NOALIAS __declspec(noalias)
#else
#define INL static inline
#define NOALIAS
#endif
struct Q5sNmo10SsSess;
typedef struct Q5sNmo10SsSessVt {
    void *s00[15];
    void (*release)(struct Q5sNmo10SsSess *s, u32 key, u32 z);   /* +0x3c */
    void *s40[10];
    void (*drop)(struct Q5sNmo10SsSess *s, u32 key);              /* +0x68 */
} Q5sNmo10SsSessVt;
typedef struct Q5sNmo10SsSess { const Q5sNmo10SsSessVt *vt; } Q5sNmo10SsSess;
typedef struct Q5sNmo10SsVec { u32 *first; u32 *last; int size; } Q5sNmo10SsVec;
typedef struct Q5sNmo10SsObj {
    const void *vt;        /* +0x00 */
    Q5sNmo10SsVec keys;    /* +0x04 */
    u32 pad10[2];
    u32 key18;             /* +0x18 */
    u32 f1c;               /* +0x1c */
} Q5sNmo10SsObj;
extern Q5sNmo10SsSess *g_ts4_session_context;
extern const char lbl_880D5B40[];
extern const char lbl_880D19F0[];
extern void *lbl_88D45B38;
extern void ts4_if_call_seq_fn_881F04B8_886131F0(void *heap, void *data, int size);
extern NOALIAS void fn_885651F8(void *data);
extern void *fn_88562DC0(void *dst, const void *src, u32 n);
extern void ts4_if_call_seq_u32_off1c_8893B190(Q5sNmo10SsObj *self);
INL u32 *q5s_nmo10_ss_copy(u32 *first, u32 *last, u32 *dest)
{
    if (first == last) {
        return dest;
    } else {
        u32 n = (u32)((char *)last - (char *)first);
        dest = (u32 *)fn_88562DC0(dest, first, n);
        return (u32 *)((char *)dest + n);
    }
}
INL void q5s_nmo10_ss_free(Q5sNmo10SsVec *b)
{
    if (b->first) {
        if (lbl_88D45B38)
            ts4_if_call_seq_fn_881F04B8_886131F0(lbl_88D45B38, b->first, b->size);
        else
            fn_885651F8(b->first);
    }
}
void ts4_session_key_list_dtor_8893B3E0(Q5sNmo10SsObj *self)
{
    Q5sNmo10SsVec *v;
    u32 *it, *end;
    self->vt = lbl_880D5B40;
    if (self->f1c) {
        ts4_if_call_seq_u32_off1c_8893B190(self);
    }
    v = &self->keys;
    end = self->keys.last;
    for (it = v->first; it != end; it++) {
        g_ts4_session_context->vt->drop(g_ts4_session_context, *it);
    }
    v->last = q5s_nmo10_ss_copy(v->last, v->last, v->first);
    {
        Q5sNmo10SsSess *ss = *(Q5sNmo10SsSess *volatile *)&g_ts4_session_context;
        ss->vt->release(ss, self->key18, 0);
    }
    q5s_nmo10_ss_free(v);
    self->vt = lbl_880D19F0;
}
