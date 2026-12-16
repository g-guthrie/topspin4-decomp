typedef unsigned int u32;

#ifndef _MSC_VER
#define __forceinline inline
#endif

extern void *lbl_88D45B38;                       /* engine heap */
extern char lbl_880D51B8[];
extern void *ts4_node_dispatch_with_target_88613268(void *heap, int size, int align, int a, int b);

#define W(o, off) (*(u32 *)((char *)(o) + (off)))

static __forceinline void ts4_obj44_part_a(void *s) { W(s, 0) = 0; W(s, 12) = 0; }
static __forceinline void ts4_obj44_part_pair(void *s) { W(s, 0) = 0; W(s, 4) = 0; }
static __forceinline void ts4_obj44_part_vt(void *s) { W(s, 0) = (u32)(unsigned long)lbl_880D51B8; W(s, 32) = 0; }
static __forceinline void ts4_obj44_part_ends(void *s) { W(s, 0) = 0; W(s, 8) = 0; }
static __forceinline void ts4_obj44_part_mask(void *s) { W(s, 12) = 0xFFFFF; W(s, 0) = 0; }

static __forceinline void *ts4_obj44_ctor(void *o)
{
    ts4_obj44_part_a((char *)o + 4);
    W(o, 20) = 0;
    ts4_obj44_part_pair((char *)o + 24);
    ts4_obj44_part_vt(o);
    W(o, 36) = 0;
    W(o, 8) = (u32)-1;
    W(o, 12) = (u32)-1;
    ts4_obj44_part_ends((char *)o + 56);
    ts4_obj44_part_mask((char *)o + 48);
    W(o, 52) = 0;
    W(o, 44) = 0;
    return o;
}

void *fn_88166DF8(void)
{
    void *p = ts4_node_dispatch_with_target_88613268(lbl_88D45B38, 0x44, 4, 0, 2);
    if (p)
        return ts4_obj44_ctor(p);
    return 0;
}

void *fn_88166EA8(void)
{
    void *p = ts4_node_dispatch_with_target_88613268(lbl_88D45B38, 0x44, 4, 0, 0);
    if (p)
        return ts4_obj44_ctor(p);
    return 0;
}
