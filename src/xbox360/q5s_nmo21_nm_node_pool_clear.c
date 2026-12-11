/* Swing_DLL.xex 0x88197408 / 0x881974B0: clear a node pool (CAtlList-style).
 * Pops every live node from the list head (+0x14) onto the free list (+0x00),
 * counting +0x1C down to zero (0x88197408 first runs the element teardown
 * ts4_if_get_u32_off0_88197360 on the payload at node+8), resets head and +0x18,
 * then releases the block chain (+0x04) twice: once from the inline clear and
 * once from the owner (the second call passes the known-null pointer).
 * Matching note (lever AI): `head = head->next` re-reading the field keeps the
 * null check after the unconditional dereference.
 * Names kept as fn_: fam4_v_000.c calls both by their fn_ names.
 * Check: tools/fn_check_ltcg.py src/xbox360/q5s_nmo21_nm_node_pool_clear.c
 *        fn_881974B0=0x881974B0 fn_88197408=0x88197408 --flags /Oc
 */
typedef unsigned int u32;
#ifndef _MSC_VER
#define __forceinline inline
#endif
extern void ts4_node_list_run_8818A530(void *p);
extern void ts4_if_get_u32_off0_88197360(void *p);
typedef struct Q5sNmo21PlNode {
    struct Q5sNmo21PlNode *next; /* +0x00 */
    u32 f4;                      /* +0x04 */
    u32 data[1];                 /* +0x08 payload */
} Q5sNmo21PlNode;
typedef struct Q5sNmo21PlPool {
    Q5sNmo21PlNode *free;   /* +0x00 */
    void *blocks;           /* +0x04 */
    u32 f8[3];
    Q5sNmo21PlNode *head;   /* +0x14 */
    u32 f18;                /* +0x18 */
    u32 count;              /* +0x1C */
} Q5sNmo21PlPool;
static __forceinline void q5s_nmo21_pl_release(Q5sNmo21PlPool *p)
{
    ts4_node_list_run_8818A530(p->blocks);
    p->blocks = 0;
    p->free = 0;
}
static __forceinline void q5s_nmo21_pl_free_node(Q5sNmo21PlPool *p, Q5sNmo21PlNode *n)
{
    if (n) {
        n->next = p->free;
        p->free = n;
    }
}
static __forceinline void q5s_nmo21_pl_reset(Q5sNmo21PlPool *p)
{
    p->head = 0;
    p->f18 = 0;
    q5s_nmo21_pl_release(p);
}
/* 0x881974B0: plain payload */
void fn_881974B0(Q5sNmo21PlPool *p)
{
    while (p->count > 0) {
        Q5sNmo21PlNode *n = p->head;
        p->head = p->head->next;
        q5s_nmo21_pl_free_node(p, n);
        p->count--;
    }
    q5s_nmo21_pl_reset(p);
    q5s_nmo21_pl_release(p);
}
/* 0x88197408: payload with a teardown */
void fn_88197408(Q5sNmo21PlPool *p)
{
    while (p->count > 0) {
        Q5sNmo21PlNode *n = p->head;
        p->head = p->head->next;
        ts4_if_get_u32_off0_88197360(n->data);
        q5s_nmo21_pl_free_node(p, n);
        p->count--;
    }
    q5s_nmo21_pl_reset(p);
    q5s_nmo21_pl_release(p);
}
