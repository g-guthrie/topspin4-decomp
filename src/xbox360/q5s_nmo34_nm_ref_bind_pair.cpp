/* Swing_DLL.xex 0x887FE7A8 (0x104, LTCG /Oc, context cx39_ctx_hash.c with ts4_index_to_name_hash_887F7BC8 included): bind the reference under the null 12-byte handle, store the descriptor's entry count in +0xc and parameter word 1 in +0x2c, then walk the n 4-byte entries of the self-relative table at +0x28, mapping each entry's first byte to its name hash: the 0xD47B6B5F entry goes to +0x30 and the 0x38B6CC11 entry to +0x34. Finally resize the vector at +0x14 to 2 zero words. The loop state lives in r5-r9 across the hash call (LTCG knows it only clobbers r10/r11); the zero word is block-scoped so it shares the hash out slot. */
typedef unsigned int u32;
typedef unsigned char u8;
#ifdef _MSC_VER
#define Q5S_NMO34_RB_INLINE static __forceinline
#else
#define Q5S_NMO34_RB_INLINE static inline
#endif
struct Q5sNmo34RbHandle12 { u32 node, offset, extra; };
struct Q5sNmo34RbRef { u32 w0; int off; u8 valid; u8 relative; };
struct Q5sNmo34RbDesc { int rel; int n; };
struct Q5sNmo34RbParams { u32 w00, w04; };
struct Q5sNmo34RbTab { int rel; int n; };
struct Q5sNmo34RbVec { u32 *first; u32 *last; };
extern "C" void fn_8892EE88(Q5sNmo34RbRef *ref, Q5sNmo34RbHandle12 h, int flag);
extern "C" void ts4_vec_resize_val_88159370(Q5sNmo34RbVec *v, u32 n, u32 *value);
extern "C" u32 *ts4_index_to_name_hash_887F7BC8(u32 *out, u8 index);
Q5S_NMO34_RB_INLINE Q5sNmo34RbDesc *q5s_nmo34_rb_get(Q5sNmo34RbRef *r)
{
    if (r->valid) return r->relative ? (Q5sNmo34RbDesc *)((char *)r - r->off) : (Q5sNmo34RbDesc *)(unsigned long)r->off;
    return 0;
}
Q5S_NMO34_RB_INLINE Q5sNmo34RbParams *q5s_nmo34_rb_params(Q5sNmo34RbDesc *d) { return (Q5sNmo34RbParams *)((char *)d + d->rel); }
struct Q5sNmo34RbSelf {
    u32 w0, w4, w8;
    int count;              /* +0x0c */
    u32 w10;
    Q5sNmo34RbVec v14;      /* +0x14 */
    u32 pad1c[3];
    Q5sNmo34RbTab *t;       /* +0x28 */
    u32 f2c;                /* +0x2c */
    u8 *e30, *e34;          /* +0x30 */
};
extern "C" void ts4_ref_bind_pair_887FE7A8(Q5sNmo34RbSelf *self, Q5sNmo34RbRef *ref)
{
    Q5sNmo34RbHandle12 h;
    Q5sNmo34RbDesc *d;
    h.node = 0;
    h.offset = 0xFFFFF;
    h.extra = 0;
    fn_8892EE88(ref, h, 0);
    d = q5s_nmo34_rb_get(ref);
    self->count = d->n;
    self->f2c = q5s_nmo34_rb_params(d)->w04;
    Q5sNmo34RbTab *t = self->t;
    if (t->n > 0) {
        int n = t->n;
        for (int i = 0; i < n; i++) {
            u8 *e = (u8 *)t + (t->rel + i * 4);
            u32 hh;
            switch (*ts4_index_to_name_hash_887F7BC8(&hh, *e)) {
            case 0x38B6CC11: self->e34 = e; break;
            case 0xD47B6B5F: self->e30 = e; break;
            }
        }
    }
    {
        u32 z = 0;
        ts4_vec_resize_val_88159370(&self->v14, 2, &z);
    }
}
