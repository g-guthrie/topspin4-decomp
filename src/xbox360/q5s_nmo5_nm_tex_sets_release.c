/* nmo5 2026-12-02: byte match on the LTCG route (/Oc, pool primer context). The per-set pointer locals
 * (ci = &c[i], gi = &t->gpu[i], cpu first) give the target induction-variable order (copy IV r29 before slot IV r28). */
/* Input/UI: release of the per-pad texture sets (Swing_DLL.xex 0x8890C930).
 * Each of the `count` sets has four {physical, ...} slots and four heap-allocated CPU copies;
 * a set's slot k is freed only when its CPU copy is present. */
typedef unsigned int u32;

typedef struct Q5sNmo5TsHeap {
    char pad[0x24];
    void *f24;          /* +0x24 default owner */
} Q5sNmo5TsHeap;
extern Q5sNmo5TsHeap *lbl_88D45B38;
void ts4_tailcall_MmFreePhysicalMemory_8857B158(void *p);
void *ts4_find_range_owner_8860D360(Q5sNmo5TsHeap *heap, void *p);
void ts4_node_visit_8860DBC8(void *owner, void *p);

typedef struct Q5sNmo5TsSlot { u32 a; void *phys; u32 b; } Q5sNmo5TsSlot;
typedef struct Q5sNmo5TsGpu { Q5sNmo5TsSlot slot[4]; } Q5sNmo5TsGpu;           /* 0x30 */
typedef struct Q5sNmo5TsCpu { char pad[0x10]; void *copy[4]; } Q5sNmo5TsCpu; /* 0x20 */
typedef struct Q5sNmo5TexSets {
    int count;          /* +0x00 */
    char pad4[0x14];
    Q5sNmo5TsGpu gpu[2];    /* +0x18 */
    Q5sNmo5TsCpu cpu[1];    /* +0x78 */
} Q5sNmo5TexSets;

static void q5s_nmo5_ts_heap_free(void *p)
{
    Q5sNmo5TsHeap *h = lbl_88D45B38;
    if (p) {
        void *o = ts4_find_range_owner_8860D360(h, p);
        if (o)
            ts4_node_visit_8860DBC8(o, p);
        else
            ts4_node_visit_8860DBC8(h->f24, p);
    }
}

static void q5s_nmo5_ts_release(void **copy, Q5sNmo5TsSlot *s)
{
    if (*copy) {
        ts4_tailcall_MmFreePhysicalMemory_8857B158(s->phys);
        q5s_nmo5_ts_heap_free(*copy);
    }
}

/* 0x8890C930 (0x160) */
void ts4_tex_sets_release_8890C930(Q5sNmo5TexSets *t)
{
    int i;
    Q5sNmo5TsCpu *c = t->cpu;
    for (i = 0; i < t->count; i++) {
        Q5sNmo5TsCpu *ci = &c[i]; Q5sNmo5TsGpu *gi = &t->gpu[i];
        q5s_nmo5_ts_release(&ci->copy[0], &gi->slot[0]);
        q5s_nmo5_ts_release(&ci->copy[1], &gi->slot[1]);
        q5s_nmo5_ts_release(&ci->copy[2], &gi->slot[2]);
        q5s_nmo5_ts_release(&ci->copy[3], &gi->slot[3]);
    }
}
