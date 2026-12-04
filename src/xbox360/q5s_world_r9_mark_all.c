/* 0x888CEDF8: recursively walk the 0x6C246CFD nodes of a handle's 0xE3727B2D chain and set each node's
 * 0x64A3FDE0 value (created as a 4-byte value when missing) to 0xFFFFFFFF. */
typedef unsigned int u32;
typedef unsigned char u8;

struct Q5sWorldMarkAll_Svc;
typedef struct Q5sWorldMarkAll_Handle {
    struct Q5sWorldMarkAll_Svc *svc;
    u32 id;
    u32 serial;
} Q5sWorldMarkAll_Handle;
typedef struct Q5sWorldMarkAll_SvcVt {
    void *s0[10];
    int *(*value)(struct Q5sWorldMarkAll_Svc *self, Q5sWorldMarkAll_Handle *h, u32 id, u32 size);   /* +0x28 */
    void *s11[33];
    void (*create)(struct Q5sWorldMarkAll_Svc *self, Q5sWorldMarkAll_Handle *parent, Q5sWorldMarkAll_Handle *out,
                   u32 *key, int type, int size, int align);                                      /* +0xB0 */
} Q5sWorldMarkAll_SvcVt;
typedef struct Q5sWorldMarkAll_Svc { const Q5sWorldMarkAll_SvcVt *vt; } Q5sWorldMarkAll_Svc;

extern Q5sWorldMarkAll_Handle *ts4_handle_forward_88610A48(Q5sWorldMarkAll_Handle *out, Q5sWorldMarkAll_Handle *src, u32 *key);
extern Q5sWorldMarkAll_Handle *ts4_handle_forward_88150770(Q5sWorldMarkAll_Handle *out, Q5sWorldMarkAll_Handle *src, u32 *key);
extern Q5sWorldMarkAll_Handle *ts4_handle_forward_88610878(Q5sWorldMarkAll_Handle *out, Q5sWorldMarkAll_Handle *src, u32 *key);
void ts4_world_mark_all_nodes_888CEDF8(void *self, Q5sWorldMarkAll_Handle h);

static __inline u8 q5s_world_mark_all_null(const Q5sWorldMarkAll_Handle *h)
{
    return h->svc == 0 || h->id == 0xFFFFF;
}

void ts4_world_mark_all_nodes_888CEDF8(void *self, Q5sWorldMarkAll_Handle h)
{
    u32 k_node = 0x6C246CFD;
    u32 k_value = 0x64A3FDE0;
    u32 k_chain = 0xE3727B2D;
    Q5sWorldMarkAll_Handle chain;
    Q5sWorldMarkAll_Handle cur;
    Q5sWorldMarkAll_Handle tmp;

    ts4_handle_forward_88610A48(&chain, &h, &k_chain);
    if (q5s_world_mark_all_null(&chain))
        return;
    ts4_handle_forward_88610A48(&cur, &chain, &k_node);
    while (!q5s_world_mark_all_null(&cur)) {
        Q5sWorldMarkAll_Handle v;
        ts4_handle_forward_88150770(&v, &cur, &k_value);
        if (q5s_world_mark_all_null(&v) == 1) {
            Q5sWorldMarkAll_Handle nv;
            nv.svc = 0;
            nv.serial = 0;
            nv.id = 0xFFFFF;
            if (!q5s_world_mark_all_null(&cur))
                cur.svc->vt->create(cur.svc, &cur, &nv, &k_value, 2, 4, 4);
            v = nv;
        }
        *v.svc->vt->value(v.svc, &v, v.id, 4) = -1;   /* signed -1: a 0xFFFFFFFF literal swaps r30/r31 */
        ts4_world_mark_all_nodes_888CEDF8(self, cur);
        cur = *ts4_handle_forward_88610878(&tmp, &cur, &k_node);
    }
}
