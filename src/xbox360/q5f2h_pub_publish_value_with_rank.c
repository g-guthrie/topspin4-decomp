/* Swing_DLL.xex 0x888E3A88: publish a value for the named record at self+0x124. Picks the rank entry of
 * the self-relative 16-byte array at +0x23C for info(+0x120)->rank(+0x1FC) (exact match, else the last
 * entry with a lower rank), then under the lock at lbl_88D45B1C+0x250 writes through the 0x18671E13 child
 * of the named handle: u32 0x1A5DFDBD = value, byte 0xB01F4F95 = 0 and pointer 0xC1D07D20 = that entry.
 * Plain route.
 * Codegen notes: the three writes are value-accessor inlines (vslot 10 with the size); the third child
 * lookup is an inlined service run (type 7, count 4, size 4) whose validity test is an early-return u8
 * inline (a `bad` local gives 7 off). */
#ifndef _MSC_VER
#define __forceinline inline
#endif
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5f2hPvSvc Q5f2hPvSvc;
typedef struct Q5f2hPvOut { Q5f2hPvSvc *f0; u32 f4, f8; } Q5f2hPvOut;
struct Q5f2hPvSvcVtbl { void *s[10]; void *(*value)(Q5f2hPvSvc *, Q5f2hPvOut *, u32, u32); void *s2[33]; void (*run)(Q5f2hPvSvc *, Q5f2hPvOut *, Q5f2hPvOut *, u32 *, u32, u32, u32); };
struct Q5f2hPvSvc { struct Q5f2hPvSvcVtbl *vt; };
typedef struct Q5f2hPvLock Q5f2hPvLock;
struct Q5f2hPvLockVt { void *s0; void (*enter)(Q5f2hPvLock *); void (*leave)(Q5f2hPvLock *); };
struct Q5f2hPvLock { struct Q5f2hPvLockVt *vt; };
typedef struct Q5f2hPvRoot { char p0[0x250]; Q5f2hPvLock lock; } Q5f2hPvRoot;
typedef struct Q5f2hPvElem { u32 w0, w4, w8; int rank; } Q5f2hPvElem;
typedef struct Q5f2hPvRelArr { int rel; int count; } Q5f2hPvRelArr;
typedef struct Q5f2hPvInfo { char p0[0x1fc]; int rank; } Q5f2hPvInfo;
typedef struct Q5f2hPvSelf { char p0[0x120]; Q5f2hPvInfo *info; char name[0x118]; Q5f2hPvRelArr *ranks; } Q5f2hPvSelf;
extern Q5f2hPvRoot *lbl_88D45B1C;
extern Q5f2hPvElem *ts4_offset_array_end16_88160BB8(Q5f2hPvRelArr *a);
extern void ts4_if_set_u32_off0_8862C0E8(Q5f2hPvOut *out, const char *name);
extern Q5f2hPvOut *ts4_handle_forward_88610778(Q5f2hPvOut *out, Q5f2hPvOut *in, u32 *key);
extern Q5f2hPvOut *ts4_init_range_and_run_service_88165088(Q5f2hPvOut *out, Q5f2hPvOut *in, u32 *key);
extern Q5f2hPvOut *ts4_init_range_and_run_service_opt_88164450(Q5f2hPvOut *out, Q5f2hPvOut *in, u32 *key, u32 count);
void ts4_pub_publish_value_with_rank_888E3A88(Q5f2hPvSelf *self, u32 value);
static __forceinline Q5f2hPvElem *q5f2h_pv_begin(Q5f2hPvRelArr *a) { Q5f2hPvElem *p = 0; if (a->rel != -1) p = (Q5f2hPvElem *)((char *)a + a->rel); return p; }
static __forceinline void q5f2h_pv_set_u32(Q5f2hPvOut *h, const u32 *v) { Q5f2hPvSvc *s = h->f0; *(u32 *)s->vt->value(s, h, h->f4, 4) = *v; }
static __forceinline void q5f2h_pv_set_u8(Q5f2hPvOut *h, const u8 *v) { Q5f2hPvSvc *s = h->f0; *(u8 *)s->vt->value(s, h, h->f4, 1) = *v; }
static __forceinline void q5f2h_pv_set_ptr(Q5f2hPvOut *h, Q5f2hPvElem *const *v) { Q5f2hPvSvc *s = h->f0; *(Q5f2hPvElem **)s->vt->value(s, h, h->f4, 4) = *v; }
static __forceinline u8 q5f2h_pv_invalid(const Q5f2hPvOut *h) { if (h->f0 == 0 || h->f4 == 0xFFFFF) return 1; return 0; }
static __forceinline Q5f2hPvOut *q5f2h_pv_child7(Q5f2hPvOut *out, Q5f2hPvOut *in, u32 *key)
{
    out->f0 = 0;
    out->f8 = 0;
    out->f4 = 0xFFFFF;
    if (!q5f2h_pv_invalid(in)) in->f0->vt->run(in->f0, in, out, key, 7, 4, 4);
    return out;
}
void ts4_pub_publish_value_with_rank_888E3A88(Q5f2hPvSelf *self, u32 value)
{
    Q5f2hPvOut name, h, o, p;
    u32 k1, k2, k3, k4;
    u8 zero;
    Q5f2hPvRelArr *a = self->ranks;
    int rank = self->info->rank;
    Q5f2hPvElem *it = q5f2h_pv_begin(a);
    Q5f2hPvElem *found = 0;
    Q5f2hPvElem *end = ts4_offset_array_end16_88160BB8(a);
    Q5f2hPvLock *lock;
    for (; it != end; ++it) {
        if (rank == it->rank) { found = it; break; }
        if (rank > it->rank) found = it;
    }
    ts4_if_set_u32_off0_8862C0E8(&name, self->name);
    lock = &lbl_88D45B1C->lock;
    lock->vt->enter(lock);
    k1 = 0x18671E13;
    ts4_handle_forward_88610778(&h, &name, &k1);
    k2 = 0x1A5DFDBD;
    q5f2h_pv_set_u32(ts4_init_range_and_run_service_88165088(&o, &h, &k2), &value);
    k3 = 0xB01F4F95;
    zero = 0;
    q5f2h_pv_set_u8(ts4_init_range_and_run_service_opt_88164450(&o, &h, &k3, 0), &zero);
    k4 = 0xC1D07D20;
    q5f2h_pv_set_ptr(q5f2h_pv_child7(&p, &h, &k4), &found);
    lock->vt->leave(lock);
}
