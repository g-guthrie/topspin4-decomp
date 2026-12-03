/* nmo34 2026-12-03: nearmiss 1 off. Swing_DLL.xex 0x887FD860 (0x188, LTCG /Oc): clear +0xc, resize the 12-byte vectors at +0x44
 * and +0x38 and the pointer vector at +0x2c to the table's entry count, then walk the 4-byte entries of the self-relative table at
 * +0x28: 0x2DE0BCE2 stores the 12-byte record (entry u16 at +2) of f20->f1c->f20 + 0x54 in src[i], 0x4463883A stores it in +0x50,
 * 0x8DA3BFCC stores the entry in +0x54; then fn_887FD7A8(self) and resize +0x14 to 3 zero words.
 * Blocker: the only diff is at 887FD9B4: target stwx r11,r8,r3 (base i*4, index first), ours stwx r11,r3,r8. Tried without effect
 * (still 1 off): i[first], *(T **)(i*4 + (char *)first), *(begin() + i), (char *)first + i*4, first[(u32)i], operator[](u32),
 * operator[](int), at(). A named value local or a local copy of first gives 3 off. The permuter (1324 candidates) found nothing.
 * Check: TS4_MATCHING_DIR=$PWD/work/matching-b215 python3 tools/fn_check_ltcg.py <this file> ts4_source_bank_bind_887FD860=0x887FD860 --flags /Oc --context src/xbox360/cx39_ctx_hash.c --include ts4_index_to_name_hash_887F7BC8
 */
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
#ifndef _MSC_VER
#define __forceinline inline
#endif
struct Q5sNmo34SbSrc;
struct Q5sNmo34SbTab { int rel; int n; };
struct Q5sNmo34SbV12 { void *first, *last, *cap; };
struct Q5sNmo34SbVu { u32 *first, *last, *cap; };
struct Q5sNmo34SbC { char pad[0x20]; char *f20; };
struct Q5sNmo34SbB { char pad[0x1c]; Q5sNmo34SbC *f1c; };
extern "C" void ts4_cx28_vec12r_resize_88161240(Q5sNmo34SbV12 *v, u32 n);
extern "C" void ts4_u32vec_fill_insert_88281CA8(void *v, Q5sNmo34SbSrc **where, u32 n, Q5sNmo34SbSrc *const *val);
extern "C" void *fn_88562DC0(void *d, const void *s, u32 n);
extern "C" u32 *ts4_index_to_name_hash_887F7BC8(u32 *out, u8 index);
extern "C" void ts4_vec_resize_val_88159370(Q5sNmo34SbVu *v, u32 n, u32 *value);
static __forceinline Q5sNmo34SbSrc **q5s_nmo34_sb_copy(Q5sNmo34SbSrc **first, Q5sNmo34SbSrc **last, Q5sNmo34SbSrc **dest)
{
    if (first == last) {
        return dest;
    } else {
        u32 n = (u32)((char *)last - (char *)first);
        dest = (Q5sNmo34SbSrc **)fn_88562DC0(dest, first, n);
        return (Q5sNmo34SbSrc **)((char *)dest + n);
    }
}
template <class T> struct Q5sNmo34SbVec {
    T *first; T *last; T *cap;
    __forceinline T *begin() { return first; }
    __forceinline T *end() { return last; }
    __forceinline u32 size() { return (u32)(last - first); }
    __forceinline T *erase(T *f, T *l) { T *p = q5s_nmo34_sb_copy(l, last, f); last = p; return f; }
    __forceinline void resize(u32 n, T val) {
        if (n < size()) erase(begin() + n, end());
        else ts4_u32vec_fill_insert_88281CA8(this, end(), n - size(), &val);
    }
    __forceinline void resize(u32 n) { resize(n, T()); }
};
struct Q5sNmo34SbSelf {
    u32 w0, w4, w8;
    u32 fc;                              /* +0x0c */
    u32 w10;
    Q5sNmo34SbVu v14;                    /* +0x14 */
    Q5sNmo34SbB *f20;                    /* +0x20 */
    u32 f24;
    Q5sNmo34SbTab *t;                    /* +0x28 */
    Q5sNmo34SbVec<Q5sNmo34SbSrc *> src;  /* +0x2c */
    Q5sNmo34SbV12 v38;                   /* +0x38 */
    Q5sNmo34SbV12 v44;                   /* +0x44 */
    char *f50;                           /* +0x50 */
    u8 *f54;                             /* +0x54 */
};
extern "C" void fn_887FD7A8(Q5sNmo34SbSelf *self);
extern "C" void ts4_source_bank_bind_887FD860(Q5sNmo34SbSelf *self)
{
    Q5sNmo34SbTab *t = self->t;
    int n;
    self->fc = 0;
    n = t->n;
    ts4_cx28_vec12r_resize_88161240(&self->v44, n);
    ts4_cx28_vec12r_resize_88161240(&self->v38, n);
    self->src.resize(n);
    for (int i = 0; i < n; i++) {
        u8 *e = (u8 *)t + (t->rel + i * 4);
        u32 hh;
        switch (*ts4_index_to_name_hash_887F7BC8(&hh, *e)) {
        case 0x2DE0BCE2: {
            int *base = (int *)(self->f20->f1c->f20 + 0x54);
            self->src.first[i] = (Q5sNmo34SbSrc *)((char *)base + *base + *(u16 *)(e + 2) * 12);
            break;
        }
        case 0x4463883A: {
            int *base = (int *)(self->f20->f1c->f20 + 0x54);
            self->f50 = (char *)base + *base + *(u16 *)(e + 2) * 12;
            break;
        }
        case 0x8DA3BFCC: self->f54 = e; break;
        }
    }
    fn_887FD7A8(self);
    {
        u32 z = 0;
        ts4_vec_resize_val_88159370(&self->v14, 3, &z);
    }
}
