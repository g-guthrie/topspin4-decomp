/* nearmiss: 0x8890CEA0, 53 off (size 0x134 vs 0x138); the original keeps -1 in callee-saved r30 across fn_882A9780 and reuses it for fn_8857B048 (ours rematerialises li -1), and stores {r, 0, 0, 0} to a 0x20-byte stack local at 0x50 that is never read (volatile here reproduces the frame size but not the slot order); arg b lands in r30 instead of r29. Open: unknown source shape for the dead local, callees fn_882A9780/fn_8857B048/fn_882A98D0/fn_8828A3B8/fn_882882A0 are unnamed. */
typedef unsigned int u32;
typedef struct Res { char pad[0x20]; u32 base; char pad2[0xc]; u32 data; } Res;
extern void *lbl_88D45B38;
extern void *ts4_crt_nh_malloc_88565258(u32 n);
extern void *ts4_node_dispatch_default_88613350(void *heap, u32 n);
extern u32 fn_882A9780(void *a, void *b, int c, int d, u32 e, int f, int g, int h);
extern void *fn_8857B048(u32 size, int a, u32 align, int prot);
extern void ts4_tsu_cleanup_end(Res *r);
extern void fn_882A98D0(Res *r, void *mem);
extern void fn_8828A3B8(Res *r, int a, int b, int c, u32 *o1, u32 *o2, u32 *o3, u32 *o4);
extern void fn_882882A0(Res *r, u32 a, u32 b);
int fn_8890CEA0(void *a, void *b, Res **out_res, void **out_mem, void **out_a, u32 *out_size)
{
    Res *r;
    u32 size;
    void *mem;
    u32 l7c, l70, l78, l74;
    int none;
    volatile struct { u32 p0, a; u32 p1; Res *r; u32 p2, c; u32 p3, d; } t;
    if (!lbl_88D45B38)
        r = (Res *)ts4_crt_nh_malloc_88565258(0x34);
    else
        r = (Res *)ts4_node_dispatch_default_88613350(lbl_88D45B38, 0x34);
    if (!r)
        return 0;
    none = -1;
    t.r = r; t.d = 0; t.c = 0; t.a = 0;
    (void)t;
    size = (fn_882A9780(a, b, 1, 4, 0x04900002, 0, 0, none) + 0xfff) & ~0xfffu;
    mem = fn_8857B048(size, none, 0x1000, 4);
    if (!mem) {
        ts4_tsu_cleanup_end(r);
        return 0;
    }
    fn_882A98D0(r, mem);
    *out_a = a;
    *out_res = r;
    *out_mem = mem;
    *out_size = size;
    fn_8828A3B8(r, 0, 0, 0, &l7c, &l70, &l78, &l74);
    *(u32 *)out_a = l70;
    fn_882882A0(r, r->base & ~0xfffu, r->data & ~0xfffu);
    return 1;
}
