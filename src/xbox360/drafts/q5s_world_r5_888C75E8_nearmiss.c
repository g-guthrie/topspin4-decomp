/* nearmiss: 51 off at 0x888C75E8, size 0x130 vs 0x12c; target computes (n+1)<<4 before the alloc and n<<4 after (rotlwi), loads lbl_88D45B38 directly into r3 and frees through a clrrwi copy; ours CSEs n<<4 and keeps lbl in r30 */
#include "include/ts4/ts4.h"
typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
extern void *fn_8856ABA0(void *dst, int c, u32 n);
void *memcpy(void *, const void *, unsigned long);
#ifdef _MSC_VER
#pragma function(memcpy)
#endif
typedef struct Q5R5Heap2 { char p0[0x24]; void *fallback; } Q5R5Heap2;
extern Q5R5Heap2 *lbl_88D45B38;
extern void *ts4_node_dispatch_with_target_88613268(void *heap, u32 size, u32 alignment, u32 flags, u32 pool);
extern void *ts4_find_range_owner_8860D360(Q5R5Heap2 *h, void *p);
extern void ts4_node_visit_8860DBC8(void *h, void *p);
typedef struct Q5R5Grp { char p0[0xc]; u16 count; u16 first; } Q5R5Grp;
typedef struct Q5R5Use { u8 grp; char p1[3]; u32 start; } Q5R5Use;
typedef struct Q5R5Remap { Q5R5Grp *grps; char p4[0x20]; Q5R5Use *ub, *ue; char p2c[0x14]; short *map; } Q5R5Remap;
static __inline void q5r5_free2(void *p)
{
    Q5R5Heap2 *h = lbl_88D45B38;
    if (p) {
        void *o = ts4_find_range_owner_8860D360(lbl_88D45B38, p);
        if (!o)
            o = h->fallback;
        ts4_node_visit_8860DBC8(o, p);
    }
}
void ts4_world_remap_vectors(Q5R5Remap *r, Ts4Vec4 *v)
{
    Q5R5Use *u;
    if (!v)
        return;
    for (u = r->ub; u != r->ue; u++) {
        Q5R5Grp *g = &r->grps[u->grp];
        u32 start = u->start;
        u16 n = g->count, first = g->first;
        Ts4Vec4 *tmp = (Ts4Vec4 *)ts4_node_dispatch_with_target_88613268(lbl_88D45B38, (n + 1) * sizeof(Ts4Vec4), 16, 0, 2);
        u16 i;
        fn_8856ABA0(tmp, 0, n * sizeof(Ts4Vec4));
        for (i = 0; i < n; i++) {
            short m = r->map[first + i];
            if (m != -1)
                tmp[m - first].v = v[start + i].v;
        }
        memcpy(&v[start], tmp, n * sizeof(Ts4Vec4));
        q5r5_free2(tmp);
    }
}
