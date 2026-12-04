/* Allocator: region-heap setup. Round the request (0 means 0x80) up to 4 KB, get the block from
 * fn_881996E8, record the two creation arguments, then under the lock at +0xA0 (critical section
 * at +8) clear the counters, set the 16-byte-aligned high/low marks (dropping 0x10 from the usable
 * size for each mark that had to move), and call vtable slot 0x74 with 0. LTCG route, /Oc, no
 * context. */
typedef unsigned int u32;
extern void RtlEnterCriticalSection(void *cs);
extern void RtlLeaveCriticalSection(void *cs);
extern u32 fn_881996E8(u32 size, u32 a, u32 b, u32 c);
typedef struct Q5sNmo21HiLock { u32 w0, w4; u32 cs[7]; } Q5sNmo21HiLock;
struct Q5sNmo21HiHeap;
typedef struct Q5sNmo21HiVt { void *s[29]; void (*reset)(struct Q5sNmo21HiHeap *h, u32 a); } Q5sNmo21HiVt;
typedef struct Q5sNmo21HiHeap {
    Q5sNmo21HiVt *vt; u32 pad04[0x1B];
    u32 f70; u32 pad74[2]; u32 base; u32 hi; u32 lo; u32 pad88[2]; u32 size; u32 f94; u32 f98; u32 f9c;
    Q5sNmo21HiLock lock;
} Q5sNmo21HiHeap;

/* 0x88197AA0 */
void ts4_region_heap_init_88197AA0(Q5sNmo21HiHeap *h, u32 size, u32 a, u32 b, u32 c)
{
    Q5sNmo21HiLock *l;
    u32 end;
    if (size == 0) size = 0x80;
    h->size = (size + 0xFFF) & ~0xFFFu;
    h->base = fn_881996E8(h->size, a, b, c);
    h->f9c = a;
    h->f70 = b;
    l = &h->lock;
    RtlEnterCriticalSection(&l->cs);
    end = h->base + h->size;
    h->f94 = 0;
    h->f98 = 0x10;
    h->hi = (end - 1) & ~0xFu;
    if (h->hi != end - 0x10) h->size -= 0x10;
    h->lo = (h->base + 0xF) & ~0xFu;
    if (h->lo != h->base) h->size -= 0x10;
    h->vt->reset(h, 0);
    RtlLeaveCriticalSection(&l->cs);
}
