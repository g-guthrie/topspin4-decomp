/* nmo34 2026-12-03: nearmiss 1 off. Swing_DLL.xex 0x887FE6A8 (0x100, LTCG /Oc): bind the reference under the null 12-byte
 * handle, store the entry count in +0xc, call fn_887FD380(self, d) and fn_887FBCA0(self, 0, &d->map, d->map.n), resize
 * +0x14 (zero words) and +0x68 to map.n, then fill +0x68: first[rec.index] = rec.value for the 20-byte records of the
 * self-relative array at d+0xc. Remaining: target `add r10,r10,r11` (rel + i*20), ours `add r10,r11,r10`. Tried:
 * (rel + i*20), (i*20 + rel), [i] / + i, address-taken rel (both orders), running byte offset (3), u32/long rel,
 * unsigned index (3), != loop (2), C++ data()/operator[] members, table/value locals.
 * Check: fn_check_ltcg.py <this> ts4_ref_map_load_887FE6A8=0x887FE6A8 --flags /Oc */
typedef unsigned int u32;
typedef unsigned char u8;
#ifdef _MSC_VER
#define Q5S_NMO34_RM_INLINE static __forceinline
#else
#define Q5S_NMO34_RM_INLINE static inline
#endif
struct Q5sNmo34RmHandle12 { u32 node, offset, extra; };
struct Q5sNmo34RmRef { u32 w0; int off; u8 valid; u8 relative; };
struct Q5sNmo34RmRec { u32 w0, w4, w8; u32 value; int index; };
struct Q5sNmo34RmArr { int rel; int n; };
struct Q5sNmo34RmDesc { int rel; int n; u32 w8; Q5sNmo34RmArr map; };
struct Q5sNmo34RmVec { u32 *first; u32 *last; };
struct Q5sNmo34RmSelf;
extern "C" void fn_8892EE88(Q5sNmo34RmRef *ref, Q5sNmo34RmHandle12 h, int flag);
extern "C" void ts4_vec_resize_val_88159370(Q5sNmo34RmVec *v, u32 n, u32 *value);
extern "C" void ts4_vec_resize_881609C8(Q5sNmo34RmVec *v, u32 n);
extern "C" void fn_887FD380(Q5sNmo34RmSelf *self, Q5sNmo34RmDesc *d);
extern "C" void fn_887FBCA0(Q5sNmo34RmSelf *self, u32 zero, Q5sNmo34RmArr *map, int n);
Q5S_NMO34_RM_INLINE Q5sNmo34RmDesc *q5s_nmo34_rm_get(Q5sNmo34RmRef *r)
{
    if (r->valid) return r->relative ? (Q5sNmo34RmDesc *)((char *)r - r->off) : (Q5sNmo34RmDesc *)(unsigned long)r->off;
    return 0;
}
struct Q5sNmo34RmSelf {
    u32 w0, w4, w8;
    int count;              /* +0x0c */
    u32 w10;
    Q5sNmo34RmVec v14;      /* +0x14 */
    u8 pad1c[0x68 - 0x1c];
    Q5sNmo34RmVec map;      /* +0x68 */
};
extern "C" void ts4_ref_map_load_887FE6A8(Q5sNmo34RmSelf *self, Q5sNmo34RmRef *ref)
{
    Q5sNmo34RmHandle12 h;
    Q5sNmo34RmDesc *d;
    h.node = 0;
    h.offset = 0xFFFFF;
    h.extra = 0;
    fn_8892EE88(ref, h, 0);
    d = q5s_nmo34_rm_get(ref);
    self->count = d->n;
    fn_887FD380(self, d);
    Q5sNmo34RmArr *m = &d->map;
    fn_887FBCA0(self, 0, &d->map, d->map.n);
    int n = d->map.n;
    {
        u32 z = 0;
        ts4_vec_resize_val_88159370(&self->v14, n, &z);
    }
    ts4_vec_resize_881609C8(&self->map, n);
    for (int i = 0; i < n; i++) {
        Q5sNmo34RmRec *e = (Q5sNmo34RmRec *)((char *)m + m->rel) + i;
        self->map.first[e->index] = e->value;
    }
}
