/* nmo34 2026-12-03: nearmiss 1 off. Swing_DLL.xex 0x887FEFA0 (LTCG /Oc): bind the reference under the null 12-byte handle, store
 * the entry count in +0xc and parameter word 1 in +0x30, walk the 4-byte entries of the self-relative table at +0x28 mapping each
 * entry's first byte to its name hash: 0x2DE0BCE2 sets +0x40 (only when still null) and 0x4463883A sets +0x44 to the 12-byte record
 * (entry u16 at +2) of the table at f20->f1c->f20 + 0x54; then fn_887FEF20(self) and resize +0x14 to 3 zero words.
 * Blocker: the only diff is at 887FF0C0, in the +0x40 case: target add r11,r8,r11 (i*4 + rel), ours add r11,r11,r8. The switch
 * key read and the +0x44 case already match with rel + i*4. Tried without effect (still 1 off): i*4 + rel, 4*i, i << 2, (u32)i*4,
 * a named offset local, a __forceinline entry helper, ((u16 *)e)[1], 12 * idx, + 2 folded inside the offset, (t + rel) + i*4.
 * Hoisting the entry pointer into a local gives 9 off; swapping the case order gives 9 off. Same i*4-first operand-order family
 * as 887FD860 (stwx) and 887FCD70 (stwx). Source is the permuter's best (self_46/ref_54 copies are permuter artifacts).
 * Check: TS4_MATCHING_DIR=$PWD/work/matching-b215 python3 tools/fn_check_ltcg.py <this file> ts4_ref_bind_init_887FEFA0=0x887FEFA0 --flags /Oc --context src/xbox360/cx39_ctx_hash.c --include ts4_index_to_name_hash_887F7BC8
 */
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
#ifdef _MSC_VER
#define Q5S_NMO34_BI_INLINE static __forceinline
#else
#define Q5S_NMO34_BI_INLINE static inline
#endif
struct Q5sNmo34BiHandle12 { u32 node, offset, extra; };
struct Q5sNmo34BiRef { u32 w0; int off; u8 valid; u8 relative; };
struct Q5sNmo34BiDesc { int rel; int n; };
struct Q5sNmo34BiParams { u32 w00, w04; };
struct Q5sNmo34BiTab { volatile int rel; int n; };
struct Q5sNmo34BiVec { u32 *first; u32 *last; };
struct Q5sNmo34BiC { char pad[0x20]; int *f20; };
struct Q5sNmo34BiB { char pad[0x1c]; Q5sNmo34BiC *f1c; };
extern "C" void fn_8892EE88(Q5sNmo34BiRef *ref, Q5sNmo34BiHandle12 h, int flag);
extern "C" void ts4_vec_resize_val_88159370(Q5sNmo34BiVec *v, u32 n, u32 *value);
extern "C" u32 *ts4_index_to_name_hash_887F7BC8(u32 *out, u8 index);
Q5S_NMO34_BI_INLINE Q5sNmo34BiDesc *q5s_nmo34_bi_get(Q5sNmo34BiRef *r)
{
    if (r->valid) return r->relative ? (Q5sNmo34BiDesc *)((char *)r - r->off) : (Q5sNmo34BiDesc *)(unsigned long)r->off;
    return 0;
}
Q5S_NMO34_BI_INLINE Q5sNmo34BiParams *q5s_nmo34_bi_params(Q5sNmo34BiDesc *d) { return (Q5sNmo34BiParams *)((char *)d + d->rel); }
struct Q5sNmo34BiSelf {
    u32 w0, w4, w8;
    int count;              /* +0x0c */
    u32 w10;
    Q5sNmo34BiVec v14;      /* +0x14 */
    u32 pad1c;
    Q5sNmo34BiB *f20;       /* +0x20 */
    u32 f24;
    Q5sNmo34BiTab *t;       /* +0x28 */
    u32 f2c;                /* +0x2c */
    u32 f30;                /* +0x30 */
    u32 key[3];             /* +0x34 */
    char *f40;              /* +0x40 */
    char *f44;              /* +0x44 */
};
extern "C" void ts4_if_call_seq_u32_off40_887FEF20(Q5sNmo34BiSelf *self);
Q5S_NMO34_BI_INLINE char *q5s_nmo34_bi_entry(Q5sNmo34BiSelf *self, u16 idx)
{
    int *base = (int *)((char *)self->f20->f1c->f20 + 0x54);
    return (char *)base + *base + idx * 12;
}
extern "C" void ts4_ref_bind_init_887FEFA0(Q5sNmo34BiSelf *self, Q5sNmo34BiRef *ref)
{ Q5sNmo34BiSelf* self_46 = self;  Q5sNmo34BiRef* ref_54 = ref; 
    Q5sNmo34BiHandle12 h;
    Q5sNmo34BiDesc *d;
    h.node = 0;
    h.offset = 0xFFFFF;
    h.extra = 0;
    fn_8892EE88(ref_54, h, 0);
    d = q5s_nmo34_bi_get(ref_54);
    self_46->count = d->n;
    self_46->f30 = q5s_nmo34_bi_params(d)->w04;
    Q5sNmo34BiTab *t = self_46->t;
    if (0 < t->n) {
        int n = t->n;
        for (int i = 0; i < n; i++) {
            u32 hh;
            switch (*ts4_index_to_name_hash_887F7BC8(&hh, *((u8 *)t + (t->rel + i * 4)))) {
            case 0x2DE0BCE2:
                if (!self_46->f40) { int *base = (int *)((char *)self_46->f20->f1c->f20 + 0x54);  { char* t494 = (char *)base; self_46->f40 = t494 + *base + (*(u16 *)((u8 *)t + (t->rel + i * 4) + 2)) * 12; } }
                break;
            case 0x4463883A: {  int *base = (int *)((char *)self_46->f20->f1c->f20 + 0x54); { char* t679; t679 = (char *)base; self_46->f44 = t679 + *base + (*(u16 *)((u8 *)t + (t->rel + i * 4) + 2)) * 12; } } break;
            }
        }
    }
    ts4_if_call_seq_u32_off40_887FEF20(self_46);
    {
        u32 z = 0;
        ts4_vec_resize_val_88159370(&self_46->v14, 3, &z);
    }
}
