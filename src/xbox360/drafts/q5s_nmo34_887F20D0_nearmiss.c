/* nmo34 2026-12-03: nearmiss 14 off (size 0x10c vs 0x108). Swing_DLL.xex 0x887F20D0 (LTCG /Oc): shut down the device: release
 * the handle +0x58, the object +0x64 and the buffer +0x68, then erase the 8-byte vector at +0x78 (copy loop with ldu/std).
 * Blocker: the erase copy loop: target computes subf r9,r10,r10 and srawi. r9 directly; ours adds an mr r10,r9 (one extra
 * instruction) and rotates registers. Same blocker as 887EC7A0 (4-byte element version). Tried sd-sd6; the permuter found nothing.
 * Check: TS4_MATCHING_DIR=$PWD/work/matching-b215 python3 tools/fn_check_ltcg.py <this file> ts4_sd_shutdown_887F20D0=0x887F20D0 --flags /Oc
 */
typedef unsigned int u32;
typedef unsigned long long u64;
typedef struct Q5sNmo34SdObj Q5sNmo34SdObj;
typedef struct Q5sNmo34SdVt { void (*dtor)(Q5sNmo34SdObj *, u32); } Q5sNmo34SdVt;
struct Q5sNmo34SdObj { Q5sNmo34SdVt *vt; };
typedef struct Q5sNmo34SdVec { u64 *begin, *end; } Q5sNmo34SdVec;
typedef struct Q5sNmo34SdSelf {
    char pad00[0x2c];
    int idx;                    /* +0x2c */
    char pad30[0x58 - 0x30];
    void *handle;               /* +0x58 */
    char pad5c[4];
    u32 f60;                    /* +0x60 */
    Q5sNmo34SdObj *obj;         /* +0x64 */
    void *buf68;                /* +0x68 */
    void *buf6c;                /* +0x6c */
    u32 *session;               /* +0x70 */
    char pad74[4];
    Q5sNmo34SdVec vec;          /* +0x78 */
    char pad80[0x90 - 0x80];
    Q5sNmo34SdObj *kids[2];     /* +0x90 */
} Q5sNmo34SdSelf;
extern unsigned int lbl_88CACF08;
extern void *KeTlsGetValue(unsigned int index);
extern void ts4_pres_session_remove_pair_888905C0(u32 session, void *a, void *b, int idx);
extern void fn_881B8360(void *p);
extern void ts4_if_get_u32_0xc_8841A820(void *alloc, void *h);
static __inline u64 *q5s_nmo34_sd_move(u64 *first, u64 *last, u64 *dest)
{
    int n;
    for (n = last - first; n > 0; --n, ++first, ++dest) *dest = *first;
    return dest;
}
static __inline void q5s_nmo34_sd_erase(Q5sNmo34SdVec *v, u64 *first, u64 *last)
{
    v->end = q5s_nmo34_sd_move(last, v->end, first);
}
static __inline void q5s_nmo34_sd_release(void **ph)
{
    void *h = *ph;
    ts4_if_get_u32_0xc_8841A820(KeTlsGetValue(lbl_88CACF08), h);
    *ph = 0;
}
void ts4_sd_shutdown_887F20D0(Q5sNmo34SdSelf *self)
{
    int i;
    for (i = 0; i < 2; i++) {
        if (self->kids[i]) self->kids[i]->vt->dtor(self->kids[i], 1);
        self->kids[i] = 0;
    }
    ts4_pres_session_remove_pair_888905C0(*self->session, self->obj, self->buf68, self->idx);
    if (self->buf6c) fn_881B8360(self->buf6c);
    self->buf6c = 0;
    if (self->buf68) fn_881B8360(self->buf68);
    self->buf68 = 0;
    self->f60 = 0;
    if (self->obj) self->obj->vt->dtor(self->obj, 1);
    self->obj = 0;
    q5s_nmo34_sd_release(&self->handle);
    q5s_nmo34_sd_erase(&self->vec, self->vec.begin, self->vec.end);
}
