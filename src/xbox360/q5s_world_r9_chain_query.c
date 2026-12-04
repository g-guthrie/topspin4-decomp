/* World handle chain query (Swing_DLL.xex, LTCG, /Oc). */
typedef unsigned int u32;
typedef unsigned char u8;

struct Q5sWorldChain_Svc;
typedef struct Q5sWorldChain_Handle {
    struct Q5sWorldChain_Svc *svc;
    u32 id;
    u32 serial;
} Q5sWorldChain_Handle;
typedef struct Q5sWorldChain_SvcVt {
    void *s[10];
    u32 (*query)(struct Q5sWorldChain_Svc *self, Q5sWorldChain_Handle *h, u32 id, u32 mode);   /* +0x28 */
} Q5sWorldChain_SvcVt;
typedef struct Q5sWorldChain_Svc { const Q5sWorldChain_SvcVt *vt; } Q5sWorldChain_Svc;

extern Q5sWorldChain_Handle *ts4_handle_forward0_88610AC8(Q5sWorldChain_Handle *out, Q5sWorldChain_Handle *src);
extern Q5sWorldChain_Handle *ts4_handle_forward0_88610948(Q5sWorldChain_Handle *out, Q5sWorldChain_Handle *src);
extern Q5sWorldChain_Handle *ts4_handle_forward_88150770(Q5sWorldChain_Handle *out, Q5sWorldChain_Handle *src, u32 *key);
extern Q5sWorldChain_Handle *ts4_reader_read_handle_881B3268(Q5sWorldChain_Handle *out, Q5sWorldChain_Handle *r);
u32 ts4_world_chain_query_last_888CDE10(Q5sWorldChain_Handle src);

static __inline u8 q5s_world_chain_null(const Q5sWorldChain_Handle *h)
{
    return h->svc == 0 || h->id == 0xFFFFF;
}

/* 0x888CDE10: walk the chain from src; for every node with a 0x0A4AC1E8 child read the child's
 * handle and query its service (slot 10, mode 1); returns the last query result */
u32 ts4_world_chain_query_last_888CDE10(Q5sWorldChain_Handle src)
{
    Q5sWorldChain_Handle cur;
    Q5sWorldChain_Handle tmp;
    u32 result = 0;
    ts4_handle_forward0_88610AC8(&cur, &src);
    while (!q5s_world_chain_null(&cur)) {
        Q5sWorldChain_Handle child;
        u32 key = 0x0A4AC1E8;
        ts4_handle_forward_88150770(&child, &cur, &key);
        if (!q5s_world_chain_null(&child)) {
            Q5sWorldChain_Handle h;
            ts4_reader_read_handle_881B3268(&h, &child);
            result = h.svc->vt->query(h.svc, &h, h.id, 1);
        }
        cur = *ts4_handle_forward0_88610948(&tmp, &cur);
    }
    return result;
}
