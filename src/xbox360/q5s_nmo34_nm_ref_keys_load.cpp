/* Swing_DLL.xex 0x887FE8B0 (0xec, LTCG /Oc): bind the reference under the null 12-byte handle {0, 0xFFFFF, 0} (fn_8892EE88), resolve it (absolute or self-relative, valid flag at +8), store the descriptor's entry count in +0xc and the value of its 0xA0C3FD16 entry (8-byte key/value records at desc + desc->rel; no null check) in +0x30, then resize the vector at +0x14 to 4 zero words and clear +0x2c. Same reference idiom as q5_gameplay_ref_params.cpp. Lever: the find keeps a found = 0 result local with break (returning from inside the loop gives a different block layout). */
typedef unsigned int u32;
typedef unsigned char u8;
#ifdef _MSC_VER
#define Q5S_NMO34_RK_INLINE static __forceinline
#else
#define Q5S_NMO34_RK_INLINE static inline
#endif
struct Q5sNmo34RkHandle12 { u32 node, offset, extra; };
struct Q5sNmo34RkRef { u32 w0; int off; u8 valid; u8 relative; };
struct Q5sNmo34RkEnt { u32 key; u32 value; };
struct Q5sNmo34RkDesc { int rel; int n; };
struct Q5sNmo34RkVec { u32 *first; u32 *last; };
extern "C" void fn_8892EE88(Q5sNmo34RkRef *ref, Q5sNmo34RkHandle12 h, int flag);
extern "C" void ts4_vec_resize_val_88159370(Q5sNmo34RkVec *v, u32 n, u32 *value);
Q5S_NMO34_RK_INLINE Q5sNmo34RkDesc *q5s_nmo34_rk_get(Q5sNmo34RkRef *r)
{
    if (r->valid) return r->relative ? (Q5sNmo34RkDesc *)((char *)r - r->off) : (Q5sNmo34RkDesc *)(unsigned long)r->off;
    return 0;
}
Q5S_NMO34_RK_INLINE Q5sNmo34RkEnt *q5s_nmo34_rk_find(Q5sNmo34RkDesc *d, u32 key)
{
    Q5sNmo34RkEnt *found = 0;
    for (int i = 0; i < d->n; i++) {
        Q5sNmo34RkEnt *e = (Q5sNmo34RkEnt *)((char *)d + d->rel) + i;
        if (e->key == key) { found = e; break; }
    }
    return found;
}
struct Q5sNmo34RkSelf {
    u32 w0, w4, w8;
    int count;              /* +0x0c */
    u32 w10;
    Q5sNmo34RkVec v14;      /* +0x14 */
    u32 pad1c[4];
    u8 b2c;                 /* +0x2c */
    u32 f30;                /* +0x30 */
};
extern "C" void ts4_ref_keys_load_887FE8B0(Q5sNmo34RkSelf *self, Q5sNmo34RkRef *ref)
{
    Q5sNmo34RkHandle12 h;
    Q5sNmo34RkDesc *d;
    h.node = 0;
    h.offset = 0xFFFFF;
    h.extra = 0;
    fn_8892EE88(ref, h, 0);
    d = q5s_nmo34_rk_get(ref);
    self->count = d->n;
    self->f30 = q5s_nmo34_rk_find(d, 0xA0C3FD16)->value;
    u32 z = 0;
    ts4_vec_resize_val_88159370(&self->v14, 4, &z);
    self->b2c = 0;
}
