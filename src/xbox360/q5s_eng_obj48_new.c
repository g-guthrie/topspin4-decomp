/* Heap factories for the 0x48-byte object with vtable lbl_880E3F20; its constructor
 * (0x887FC040, cx52_ctor.c) is expanded inline here (eng subsystem, Q5S round 3). */
typedef unsigned int u32;

#ifndef _MSC_VER
#define __forceinline inline
#endif

extern void *lbl_88D45B38;                       /* engine heap */
extern char lbl_880E3F20[];
extern void *ts4_node_dispatch_with_target_88613268(void *heap, int size, int align, int a, int b);

#define W(o, off) (*(u32 *)((char *)(o) + (off)))

static __forceinline void ts4_obj48_part_a(void *s) { W(s, 0) = 0; W(s, 12) = 0; }
static __forceinline void ts4_obj48_part_pair(void *s) { W(s, 0) = 0; W(s, 4) = 0; }
static __forceinline void ts4_obj48_part_vt(void *s) { W(s, 0) = (u32)(unsigned long)lbl_880E3F20; W(s, 32) = 0; }
static __forceinline void ts4_obj48_part_ends(void *s) { W(s, 0) = 0; W(s, 8) = 0; }
static __forceinline void ts4_obj48_part_mask(void *s) { W(s, 12) = 0xFFFFF; W(s, 0) = 0; }

static __forceinline void *ts4_obj48_ctor(void *o)
{
    ts4_obj48_part_a((char *)o + 4);
    W(o, 20) = 0;
    ts4_obj48_part_pair((char *)o + 24);
    ts4_obj48_part_vt(o);
    W(o, 36) = 0;
    W(o, 8) = (u32)-1;
    W(o, 12) = (u32)-1;
    ts4_obj48_part_ends((char *)o + 52);
    ts4_obj48_part_mask((char *)o + 44);
    ts4_obj48_part_pair((char *)o + 64);
    return o;
}

/* 0x881B5EA8 */
void *ts4_obj48_new_mode2_881B5EA8(void)
{
    void *p = ts4_node_dispatch_with_target_88613268(lbl_88D45B38, 0x48, 4, 0, 2);
    if (p)
        return ts4_obj48_ctor(p);
    return 0;
}

/* 0x881B7238 */
void *ts4_obj48_new_881B7238(void)
{
    void *p = ts4_node_dispatch_with_target_88613268(lbl_88D45B38, 0x48, 4, 0, 0);
    if (p)
        return ts4_obj48_ctor(p);
    return 0;
}
