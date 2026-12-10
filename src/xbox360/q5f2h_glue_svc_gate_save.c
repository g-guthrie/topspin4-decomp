/* Swing_DLL.xex 0x88925640: serialise the gate that ts4_svc_slot_save_887EBAF8 writes first. Writes a
 * 0x14-byte header {+0x20, +0x30, +0x2C, record count +0x48, offset of +0x4C inside the block + 0x14, or
 * -1 with no records} and then the block +0x24 (+0x28 bytes) through the stream's vslot 4; returns 1
 * when both writes were complete. While the block is written the 16-byte records returned by vslot 25
 * are moved into a temporary array and zeroed in place, then restored and the array freed.
 * Plain route.
 * Codegen notes: the records are copied field by field through an inline (a struct assignment walks the
 * array with `addi` instead of the `subi base,4` / `stwu` form); the array helper ends in `else p = 0;
 * return p;` for the `b; mr r3,r28` join. */
#ifndef _MSC_VER
#define __forceinline inline
#endif
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5f2hGsRec { u32 a, b, c, d; } Q5f2hGsRec;
typedef struct Q5f2hGsHdr { u32 w0, w4, w8, count; int offset; } Q5f2hGsHdr;
typedef struct Q5f2hGsGate Q5f2hGsGate;
typedef struct Q5f2hGsGateVt { void *slots[25]; Q5f2hGsRec *(*get)(Q5f2hGsGate *self, u32 index); } Q5f2hGsGateVt;
struct Q5f2hGsGate { Q5f2hGsGateVt *vt; char p4[0x1c]; u32 f20; char *f24; int f28; u32 f2c, f30; char p34[0x14]; u32 count; char *f4c; };
typedef struct Q5f2hGsStream Q5f2hGsStream;
typedef struct Q5f2hGsStreamVt { void *slots[4]; int (*write)(Q5f2hGsStream *self, const void *p, int n); } Q5f2hGsStreamVt;
struct Q5f2hGsStream { Q5f2hGsStreamVt *vt; };
typedef struct Q5f2hGsHeap { char pad[0x24]; void *f24; } Q5f2hGsHeap;
extern Q5f2hGsHeap *lbl_88D45B38;
extern void *ts4_node_dispatch_with_target_88613268(void *heap, u32 size, u32 alignment, u32 flags, u32 pool);
extern void *ts4_find_range_owner_8860D360(Q5f2hGsHeap *heap, void *p);
extern void ts4_node_visit_8860DBC8(void *owner, void *p);
u8 ts4_svc_gate_save_88925640(Q5f2hGsGate *self, Q5f2hGsStream *s);
static __forceinline void q5f2h_gs_rec_init(Q5f2hGsRec *r) { r->a = 0; r->b = 0; r->c = 0; r->d = 0; }
static __forceinline void q5f2h_gs_rec_copy(Q5f2hGsRec *d, const Q5f2hGsRec *r) { d->a = r->a; d->b = r->b; d->c = r->c; d->d = r->d; }
static __forceinline Q5f2hGsRec *q5f2h_gs_rec_array_new(u32 n)
{
    Q5f2hGsRec *p = (Q5f2hGsRec *)ts4_node_dispatch_with_target_88613268(lbl_88D45B38, n * 16 + 4, 4, 0, 0);
    if (p) {
        Q5f2hGsRec *q = p;
        int i;
        for (i = n - 1; i >= 0; --i) { q5f2h_gs_rec_init(q); ++q; }
    } else {
        p = 0;
    }
    return p;
}
static __forceinline void q5f2h_gs_heap_free(void *p)
{
    Q5f2hGsHeap *h = lbl_88D45B38;
    void *r = ts4_find_range_owner_8860D360(h, p);
    if (r) ts4_node_visit_8860DBC8(r, p);
    else ts4_node_visit_8860DBC8(h->f24, p);
}
u8 ts4_svc_gate_save_88925640(Q5f2hGsGate *self, Q5f2hGsStream *s)
{
    u8 ok = 0;
    if (s) {
        Q5f2hGsHdr h;
        Q5f2hGsRec *tmp = 0;
        u32 i;
        h.w0 = self->f20;
        h.w4 = self->f30;
        h.w8 = self->f2c;
        h.count = self->count;
        if (h.count) {
            h.offset = self->f4c - self->f24 + 0x14;
            tmp = q5f2h_gs_rec_array_new(h.count);
            for (i = 0; i < h.count; ++i) {
                Q5f2hGsRec *r = self->vt->get(self, i);
                q5f2h_gs_rec_copy(&tmp[i], r);
                q5f2h_gs_rec_init(r);
            }
        } else {
            h.offset = -1;
        }
        if (s->vt->write(s, &h, 0x14) == 0x14) {
            int n = self->f28;
            ok = s->vt->write(s, self->f24, n) == n;
        }
        if (tmp) {
            for (i = 0; i < h.count; ++i)
                q5f2h_gs_rec_copy(self->vt->get(self, i), &tmp[i]);
            q5f2h_gs_heap_free(tmp);
        }
    }
    return ok;
}
