/* Swing_DLL.xex 0x887FE9A0 (0xf4, LTCG /Oc): sibling of ts4_ref_keys_load_887FE8B0: bind the reference under the null 12-byte handle, store the descriptor's entry count in +0xc and the value of its 0xF470BF72 entry in +0x2c, push self onto the list at +0x20 (ts4_u32_vec_push_887F81B0), then resize the vector at +0x14 to 3 zero words. */
typedef unsigned int u32;
typedef unsigned char u8;
#ifdef _MSC_VER
#define Q5S_NMO34_RP_INLINE static __forceinline
#else
#define Q5S_NMO34_RP_INLINE static inline
#endif
struct Q5sNmo34RpHandle12 { u32 node, offset, extra; };
struct Q5sNmo34RpRef { u32 w0; int off; u8 valid; u8 relative; };
struct Q5sNmo34RpEnt { u32 key; u32 value; };
struct Q5sNmo34RpDesc { int rel; int n; };
struct Q5sNmo34RpVec { u32 *first; u32 *last; };
extern "C" void fn_8892EE88(Q5sNmo34RpRef *ref, Q5sNmo34RpHandle12 h, int flag);
extern "C" void ts4_vec_resize_val_88159370(Q5sNmo34RpVec *v, u32 n, u32 *value);
Q5S_NMO34_RP_INLINE Q5sNmo34RpDesc *q5s_nmo34_rp_get(Q5sNmo34RpRef *r)
{
    if (r->valid) return r->relative ? (Q5sNmo34RpDesc *)((char *)r - r->off) : (Q5sNmo34RpDesc *)(unsigned long)r->off;
    return 0;
}
Q5S_NMO34_RP_INLINE Q5sNmo34RpEnt *q5s_nmo34_rp_find(Q5sNmo34RpDesc *d, u32 key)
{
    Q5sNmo34RpEnt *found = 0;
    for (int i = 0; i < d->n; i++) {
        Q5sNmo34RpEnt *e = (Q5sNmo34RpEnt *)((char *)d + d->rel) + i;
        if (e->key == key) { found = e; break; }
    }
    return found;
}
struct Q5sNmo34RpSelf {
    u32 w0, w4, w8;
    int count;              /* +0x0c */
    u32 w10;
    Q5sNmo34RpVec v14;      /* +0x14 */
    u32 pad1c;
    void *list;             /* +0x20 */
    u32 pad24[2];
    u32 f2c;                /* +0x2c */
};
extern "C" void ts4_u32_vec_push_887F81B0(void *vec, Q5sNmo34RpSelf *item);
extern "C" void ts4_ref_reg_load_887FE9A0(Q5sNmo34RpSelf *self, Q5sNmo34RpRef *ref)
{
    Q5sNmo34RpHandle12 h;
    Q5sNmo34RpDesc *d;
    h.node = 0;
    h.offset = 0xFFFFF;
    h.extra = 0;
    fn_8892EE88(ref, h, 0);
    d = q5s_nmo34_rp_get(ref);
    self->count = d->n;
    self->f2c = q5s_nmo34_rp_find(d, 0xF470BF72)->value;
    ts4_u32_vec_push_887F81B0(self->list, self);
    u32 z = 0;
    ts4_vec_resize_val_88159370(&self->v14, 3, &z);
}
