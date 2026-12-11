/* Swing_DLL.xex 0x8827A040: builds a table sized from a record source: asks the source (vtable
   slot 0x4C) for its block of 0x50-byte records, sums their +4 counts, allocates count 64-byte
   slots behind a 16-byte count header on the main heap, and stores the source and block +0x28. */
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct EngTRec {
    u32 f0;
    u32 count;
    u8 pad8[0x48];
} EngTRec;

typedef struct EngTBlock {
    int off;
    u32 count;
    u8 pad8[0x20];
    u32 f28;
} EngTBlock;

typedef struct EngTSrc EngTSrc;
typedef struct EngTSrcVt {
    u8 pad[0x4c];
    EngTBlock *(*records)(EngTSrc *self, int arg);
} EngTSrcVt;
struct EngTSrc {
    EngTSrcVt *vt;
};

typedef struct EngTSlot {
    u8 b[0x40];
} EngTSlot;

typedef struct EngTTable {
    EngTSlot *slots;
    u32 count;
    u32 f8;
    EngTSrc *src;
    u8 f10;
    u8 f11;
} EngTTable;

extern void *ts4_node_dispatch_with_target_88613268(void *heap, u32 size, u32 alignment, u32 flags, u32 pool);
extern void *lbl_88D45B38;

void ts4_rec50_table_init_8827A040(EngTTable *self, EngTSrc *src)
{
    EngTBlock *b = src->vt->records(src, 0);
    u32 n = 0;
    EngTRec *end = 0;
    EngTRec *it;
    EngTSlot *slots;
    u32 *p;
    if (b->off != -1)
        end = (EngTRec *)((char *)b + (b->off + b->count * 0x50));
    it = 0;
    if (b->off != -1)
        it = (EngTRec *)((char *)b + b->off);
    for (; it != end; it++)
        n += it->count;
    p = (u32 *)ts4_node_dispatch_with_target_88613268(lbl_88D45B38, n * 0x40 + 0x10, 0x10, 0, 2);
    if (p) {
        p[0] = n;
        slots = (EngTSlot *)(p + 4);
    } else
        slots = 0;
    self->slots = slots;
    self->count = n;
    self->f11 = 1;
    self->f10 = 0;
    self->f8 = b->f28;
    self->src = src;
}
