/* Input/IO: ring of 0x20-byte slots with a GPU resource per slot (Swing_DLL.xex, 0x8890CB18). */
typedef unsigned int u32;

typedef struct Q5sGpuRes { char pad[8]; void *resource; } Q5sGpuRes;
typedef struct Q5sRingSlot { Q5sGpuRes *res; char pad4[0x1c]; } Q5sRingSlot;
typedef struct Q5sRing {
    int count;                 /* +0x00 */
    char pad4[0x10];
    int cur;                   /* +0x14 */
    char pad18[0x70];
    Q5sRingSlot slots[1];      /* +0x88 */
} Q5sRing;

int KeGetCurrentProcessType(void);
extern void **__imp_VdGlobalDevice;
extern void **__imp_VdGlobalXamDevice;
void fn_88292698(void *device, void *resource, int a, int b);

/* 0x8890CB18 (0xA0): the slot after `cur` (wrapping to 0 past the end or on an empty
 * slot) releases its resource on the current D3D device (fn_88292698(dev, res, 5, 0)). */
void ts4_ring_release_next_8890CB18(Q5sRing *r)
{
    int i = r->cur + 1;
    Q5sGpuRes *g;
    if (i >= r->count || r->slots[i].res == 0)
        i = 0;
    g = r->slots[i].res;
    if (g) {
        void *dev = KeGetCurrentProcessType() == 2 ? *__imp_VdGlobalXamDevice : *__imp_VdGlobalDevice;
        if (g->resource)
            fn_88292698(dev, g->resource, 5, 0);
    }
}
