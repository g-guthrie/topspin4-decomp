/* 0x881C5AA8: (re)allocate the u32 count table at +0x14 and refresh. */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5f1jRatioCounts {
    char pad00[0x14];
    u32 *counts; /* 0x14 */
    u32 pad18;
    u32 n;       /* 0x1c */
} Q5f1jRatioCounts;
typedef struct Q5f1jAllocTag {
    u32 id;
    u32 flags;
} Q5f1jAllocTag;
extern void ts4_handler_run_node_881992A8(void *a, void *p);
extern void *ts4_dispatch2_88199068(void *a, u32 size, void *req);
#ifdef _MSC_VER
extern void *memset(void *dst, int c, unsigned int n);
#else
#include <string.h>
#endif
extern void ts4_ratio_counts_update_881C5BD8(Q5f1jRatioCounts *o);

int ts4_ratio_counts_reset_881C5AA8(Q5f1jRatioCounts *self, u32 n, u8 alloc)
{
    if (self->counts) {
        ts4_handler_run_node_881992A8(0, self->counts);
        self->counts = 0;
    }
    if (alloc) {
        Q5f1jAllocTag tag;
        u32 bytes = n <= 0x3fffffff ? n * 4 : 0xffffffff;
        tag.id = 1000;
        tag.flags = 0;
        self->counts = (u32 *)ts4_dispatch2_88199068(0, bytes, &tag);
        if (!self->counts) return 0;
        memset(self->counts, 0, n * 4);
    }
    self->n = n;
    ts4_ratio_counts_update_881C5BD8(self);
    return 1;
}
