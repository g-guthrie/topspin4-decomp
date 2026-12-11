/* Constructors of objects holding a pool-allocated list member ({pool, head}).
 *
 * The list's allocator constructor first makes sure the default pool exists (inline registry lookup
 * of id 0xDE83167B, else ts4_if_call_seq_fn_88883CD0_8860D250), fetches the pool into a dead
 * temporary and then into the list's pool word; the list then allocates its sentinel node
 * (ts4_node_alloc_for_owner_88613570) and links it to itself.
 *
 * Swing_DLL.xex 0x8816D788 (0xAC, the list constructor itself, 0xC-byte nodes)
 * Swing_DLL.xex 0x889377F8 (0xDC, vt lbl_880D5C8C, list at +0x0C with 0xC-byte nodes, member ctor
 *                           fn_8816DEA0 at +0x14, +0x44 from the session context's config)
 * Swing_DLL.xex 0x88999F38 (0xBC, event base fn_88617D88, vt lbl_880D2DEC, g_ts4_online_state = this,
 *                           list at +0x24 with 0x34-byte nodes)
 *
 * Codegen notes: the pool check reads the registry global into a local (`void *g = lbl_88D45B38;`)
 * and tests the lookup result after the if; reading the global directly swaps r29/r30.
 * LTCG /Oc with context pp1_pool_primer.c. */
typedef unsigned int u32;
typedef unsigned short u16;
#ifndef _MSC_VER
#define __forceinline inline
#endif
typedef struct Q5sNmo11PlNode { struct Q5sNmo11PlNode *next; struct Q5sNmo11PlNode *prev; } Q5sNmo11PlNode;
typedef struct Q5sNmo11PlList { u32 pool; Q5sNmo11PlNode *head; } Q5sNmo11PlList;
typedef struct Q5sNmo11PlSessD { char pad[0x1c]; struct { char pad[0x10]; u16 h10; } *cfg; } Q5sNmo11PlSessD;
typedef struct Q5sNmo11PlObjD {
    const void *vt; u32 w04; u32 w08;
    Q5sNmo11PlList list;       /* +0x0C */
    char sub[0x30];            /* +0x14 */
    u16 h44;
} Q5sNmo11PlObjD;
extern const char lbl_880D5C8C[];
extern void *lbl_88D45B38;
extern Q5sNmo11PlSessD *g_ts4_session_context;
extern u32 ts4_id_registry_find_88618998(void *reg, u32 id);
extern u32 ts4_if_call_seq_fn_88883CD0_8860D250(void *reg);
extern u32 ts4_if_call_seq_u32_lbl_88D45B38_8816DFB8(u32 *slot);
extern Q5sNmo11PlNode *ts4_node_alloc_for_owner_88613570(u32 pool, u32 size, u32 align, Q5sNmo11PlList *owner);
extern void fn_8816DEA0(void *sub);

static __forceinline void q5s_nmo11_pl_touch(void)
{
    u32 p = 0;
    void *g = lbl_88D45B38;
    if (g != 0)
        p = ts4_id_registry_find_88618998(g, 0xDE83167B);
    if (p == 0) {
        g = lbl_88D45B38;
        if (g != 0)
            ts4_if_call_seq_fn_88883CD0_8860D250(g);
    }
}

static __forceinline void q5s_nmo11_pl_list_init(Q5sNmo11PlList *l, u32 size)
{
    Q5sNmo11PlNode *n;
    q5s_nmo11_pl_touch();
    {
        u32 tmp = 0;
        ts4_if_call_seq_u32_lbl_88D45B38_8816DFB8(&tmp);
    }
    l->pool = 0;
    ts4_if_call_seq_u32_lbl_88D45B38_8816DFB8(&l->pool);
    l->head = 0;
    n = ts4_node_alloc_for_owner_88613570(l->pool, size, 4, l);
    n->next = n;
    n->prev = n;
    l->head = n;
}

Q5sNmo11PlList *ts4_pool_list_ctor_8816D788(Q5sNmo11PlList *l)
{
    q5s_nmo11_pl_list_init(l, 0xc);
    return l;
}

typedef struct Q5sNmo11PlObjE {
    const void *vt; char base[0x18]; u32 w1c; u32 w20;
    Q5sNmo11PlList list;       /* +0x24 */
    u32 w2c; u32 w30;
} Q5sNmo11PlObjE;
extern const char lbl_880D2DEC[];
extern Q5sNmo11PlObjE *g_ts4_online_state;
extern void fn_88617D88(void *o);

Q5sNmo11PlObjE *ts4_pool_list_online_ctor_88999F38(Q5sNmo11PlObjE *o)
{
    fn_88617D88(o);
    o->vt = lbl_880D2DEC;
    o->w1c = 0;
    o->w20 = 0;
    g_ts4_online_state = o;
    q5s_nmo11_pl_list_init(&o->list, 0x34);
    o->w30 = 0;
    return o;
}

Q5sNmo11PlObjD *ts4_pool_list_obj_ctor_889377F8(Q5sNmo11PlObjD *o)
{
    o->w04 = (u32)-1;
    o->vt = lbl_880D5C8C;
    q5s_nmo11_pl_list_init(&o->list, 0xc);
    {
        u32 tmp = 0;
        ts4_if_call_seq_u32_lbl_88D45B38_8816DFB8(&tmp);
    }
    fn_8816DEA0(o->sub);
    o->h44 = 0;
    o->w08 = 0;
    o->h44 = g_ts4_session_context->cfg->h10;
    return o;
}
