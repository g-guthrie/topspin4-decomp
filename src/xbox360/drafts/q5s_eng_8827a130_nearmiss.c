/* nearmiss: 54 off; target saves r26-r31 (frame 0x90) keeping &src->pairs/&src->words live in callee-saved regs and re-reads words.first after the empty test; C pointer-local forms give frame 0x80 and shifted regs. Likely needs the original C++ vector copy-ctor/assign inlines (vector<u64>/vector<u32> types not yet in shared headers). */
/* 0x8827A130: copy constructor of the 0x20-byte record used by the vectors at 0x8827A7B8 / 0x8827ABC0:
 * { u32 id; vector<u64> pairs (+0x4); u32 k10; vector<u32> words (+0x14) }. Both vectors start empty, reserve
 * (50 / 20), resize to the source size, then copy the source elements (memmove for the words, a counted doubleword
 * loop for the pairs). Returns dest. */
typedef unsigned int u32;
typedef unsigned long long u64;
#ifdef _MSC_VER
#define INL static __forceinline
#else
#define INL static inline
#endif

typedef struct EngU64Vec { u64 *first; u64 *last; u64 *end; } EngU64Vec;
typedef struct EngU32Vec { u32 *first; u32 *last; u32 *end; } EngU32Vec;
typedef struct EngRec20 {
    u32 id;
    EngU64Vec pairs;
    u32 k10;
    EngU32Vec words;
} EngRec20;

extern void fn_882642E0(EngU64Vec *v, u32 n);
extern void fn_8827A2E8(EngU64Vec *v, u32 n);
extern void fn_881705B0(EngU32Vec *v, u32 n);
extern void ts4_vec_resize_881609C8(EngU32Vec *v, u32 n);
extern void *fn_88562DC0(void *dst, const void *src, u32 n);

INL u32 *eng_copy_u32(const u32 *first, const u32 *last, u32 *dest)
{
    if (first != last) {
        u32 n = (u32)((const char *)last - (const char *)first);
        dest = (u32 *)fn_88562DC0(dest, first, n);
        dest = (u32 *)((char *)dest + n);
    }
    return dest;
}

INL u64 *eng_copy_u64(const u64 *first, const u64 *last, u64 *dest)
{
    int n;
    for (n = (int)(last - first); 0 < n; --n) {
        *dest = *first;
        ++dest;
        ++first;
    }
    return dest;
}

EngRec20 *ts4_rec20_copy_8827A130(EngRec20 *self, const EngRec20 *src)
{
    EngU64Vec *dp;
    EngU32Vec *dw;
    const EngU64Vec *sp;
    const EngU32Vec *sw;
    self->id = src->id;
    dp = &self->pairs;
    dp->first = 0;
    dp->last = 0;
    dp->end = 0;
    self->k10 = src->k10;
    dw = &self->words;
    dw->first = 0;
    dw->last = 0;
    dw->end = 0;
    fn_882642E0(dp, 0x32);
    sp = &src->pairs;
    fn_8827A2E8(dp, (u32)(sp->last - sp->first));
    fn_881705B0(dw, 0x14);
    sw = &src->words;
    ts4_vec_resize_881609C8(dw, (u32)(sw->last - sw->first));
    if (sw->first != sw->last)
        eng_copy_u32(sw->first, sw->last, dw->first);
    if (sp->first != sp->last)
        eng_copy_u64(sp->first, sp->last, dp->first);
    return self;
}
