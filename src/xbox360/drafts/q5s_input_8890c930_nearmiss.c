/* nmo5 2026-12-02: MATCHED in src/xbox360/q5s_nmo5_nm_tex_sets_release.c (spec work/specs/Q5S/q5s_nmo5_nm_tex_sets_release.json, LTCG /Oc + pp1). Fix: per-iteration pointer locals ci = &c[i]; gi = &t->gpu[i]; (cpu first) set the IV init order. */
/* nearmiss: 2 off (/Oc); IV init order of addi r29,r11,0x14 / addi r28,r3,0x28 swapped; perm_auto cannot mutate the inline release helper */
/* Input/UI: release of the per-pad texture sets (Swing_DLL.xex 0x8890C930).
 * Each of the `count` sets has four {physical, ...} slots and four heap-allocated CPU copies;
 * a set's slot k is freed only when its CPU copy is present. */
typedef unsigned int u32;

typedef struct Q5sTsHeap {
    char pad[0x24];
    void *f24;          /* +0x24 default owner */
} Q5sTsHeap;
extern Q5sTsHeap *lbl_88D45B38;
void ts4_tailcall_MmFreePhysicalMemory_8857B158(void *p);
void *ts4_find_range_owner_8860D360(Q5sTsHeap *heap, void *p);
void ts4_node_visit_8860DBC8(void *owner, void *p);

typedef struct Q5sTsSlot { u32 a; void *phys; u32 b; } Q5sTsSlot;
typedef struct Q5sTsGpu { Q5sTsSlot slot[4]; } Q5sTsGpu;           /* 0x30 */
typedef struct Q5sTsCpu { char pad[0x10]; void *copy[4]; } Q5sTsCpu; /* 0x20 */
typedef struct Q5sTexSets {
    int count;          /* +0x00 */
    char pad4[0x14];
    Q5sTsGpu gpu[2];    /* +0x18 */
    Q5sTsCpu cpu[1];    /* +0x78 */
} Q5sTexSets;

static void q5s_ts_heap_free(void *p)
{
    Q5sTsHeap *h = lbl_88D45B38;
    if (p) {
        void *o = ts4_find_range_owner_8860D360(h, p);
        if (o)
            ts4_node_visit_8860DBC8(o, p);
        else
            ts4_node_visit_8860DBC8(h->f24, p);
    }
}

static void q5s_ts_release(void **copy, Q5sTsSlot *s)
{
    if (*copy) {
        ts4_tailcall_MmFreePhysicalMemory_8857B158(s->phys);
        q5s_ts_heap_free(*copy);
    }
}

/* 0x8890C930 (0x160) */
void ts4_tex_sets_release_8890C930(Q5sTexSets *t)
{
    int i;
    Q5sTsCpu *c = t->cpu;
    for (i = 0; i < t->count; i++) {
        q5s_ts_release(&c[i].copy[0], &t->gpu[i].slot[0]);
        q5s_ts_release(&c[i].copy[1], &t->gpu[i].slot[1]);
        q5s_ts_release(&c[i].copy[2], &t->gpu[i].slot[2]);
        q5s_ts_release(&c[i].copy[3], &t->gpu[i].slot[3]);
    }
}
