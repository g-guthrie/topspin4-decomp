/* Swing_DLL.xex 0x887E9290 (0xf4, LTCG /Oc): enter a load request. On the first entry (depth +0xc of ctx->cnt is 0)
 * set depth 1, look the request key up (ts4_reltbl_find_e34_by_key_887CE950), optionally validate its chain, store
 * the node in the request, attach it, and flag self+0x31c when the node hash is 0x23290DD4 or 0x9EF124BD; returns
 * true on failure. Nested entries bump depth and return !fn_887E8F28(self, req->node).
 * Levers: the nested-path increment through a volatile lvalue gives the depth reload and the r30/r31 assignment;
 * `0 == f()` keeps the `clrlwi; addi 0; cntlzw` (tips line 116).
 * Check: fn_check_ltcg.py <this> ts4_ld_enter_887E9290=0x887E9290 --flags /Oc */
typedef unsigned int u32;
typedef unsigned char u8;
extern "C" {
typedef struct Q5sNmo33LdNode { char pad[0x18]; u32 hash; } Q5sNmo33LdNode;
typedef struct Q5sNmo33LdCnt { char pad[0xc]; int depth; } Q5sNmo33LdCnt;
typedef struct Q5sNmo33LdCtx { char pad[0xc]; Q5sNmo33LdCnt *cnt; } Q5sNmo33LdCtx;
typedef struct Q5sNmo33LdReq { u32 key; Q5sNmo33LdNode *node; u8 check; u8 flag; } Q5sNmo33LdReq;
typedef struct Q5sNmo33LdSelf { char pad[0x31c]; u8 special; } Q5sNmo33LdSelf;
extern Q5sNmo33LdNode *ts4_reltbl_find_e34_by_key_887CE950(Q5sNmo33LdSelf *, u32 *);
extern bool ts4_rel_chain_valid_887E1748(Q5sNmo33LdNode *);
extern bool ts4_attach_node_887E69C8(Q5sNmo33LdSelf *, Q5sNmo33LdNode *, u8);
extern bool fn_887E8F28(Q5sNmo33LdSelf *, Q5sNmo33LdNode *);
}
extern "C" bool ts4_ld_enter_887E9290(Q5sNmo33LdSelf *self, Q5sNmo33LdCtx *c, Q5sNmo33LdReq *q)
{
    Q5sNmo33LdCnt *k = c->cnt;
    Q5sNmo33LdNode *n;
    if (k->depth == 0) {
        k->depth = 1;
        n = ts4_reltbl_find_e34_by_key_887CE950(self, &q->key);
        if (!n)
            return true;
        if (q->check && !ts4_rel_chain_valid_887E1748(n))
            return true;
        q->node = n;
        if (!ts4_attach_node_887E69C8(self, n, q->flag))
            return true;
        self->special = n->hash == 0x23290DD4u || n->hash == 0x9EF124BDu;
        return false;
    }
    (*(volatile int *)&k->depth)++;
    return 0 == fn_887E8F28(self, q->node);
}
