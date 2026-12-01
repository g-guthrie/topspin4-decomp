/* 0x886E7CC8: set the enabled flag on the object and its peer, publish it (as 0 / 0xFFFFFFFF) to the
 * 0x64A3FDE0 value of the bound handle and of every 0x6C246CFD node in its 0xE3727B2D chain. */
typedef unsigned int u32;
typedef unsigned char u8;

#define Q5S_SWAN_FLAG_MASK(x) ((x) ? -1 : 0)
struct Q5sSwanFlag_Svc;
typedef struct Q5sSwanFlag_Handle {
    struct Q5sSwanFlag_Svc *svc;
    u32 id;
    u32 serial;
} Q5sSwanFlag_Handle;
typedef struct Q5sSwanFlag_SvcVt {
    void *s[10];
    u32 *(*value)(struct Q5sSwanFlag_Svc *self, Q5sSwanFlag_Handle *h, u32 id, u32 size);   /* +0x28 */
} Q5sSwanFlag_SvcVt;
typedef struct Q5sSwanFlag_Svc { const Q5sSwanFlag_SvcVt *vt; } Q5sSwanFlag_Svc;

typedef struct Q5sSwanFlag_Peer {
    char pad0[8];
    u8 enabled;
} Q5sSwanFlag_Peer;

typedef struct Q5sSwanFlag_Self {
    char pad0[8];
    u8 enabled;                 /* +0x08 */
    char pad9[0x1B];
    Q5sSwanFlag_Peer *peer;     /* +0x24 */
    Q5sSwanFlag_Handle handle;  /* +0x28 */
} Q5sSwanFlag_Self;

extern Q5sSwanFlag_Handle *ts4_handle_forward_88610A48(Q5sSwanFlag_Handle *out, Q5sSwanFlag_Handle *src, u32 *key);
extern Q5sSwanFlag_Handle *ts4_handle_forward_88150770(Q5sSwanFlag_Handle *out, Q5sSwanFlag_Handle *src, u32 *key);
extern Q5sSwanFlag_Handle *ts4_handle_forward0_88610AC8(Q5sSwanFlag_Handle *out, Q5sSwanFlag_Handle *src);
extern Q5sSwanFlag_Handle *ts4_handle_forward0_88610948(Q5sSwanFlag_Handle *out, Q5sSwanFlag_Handle *src);
extern u32 *ts4_handle_release_881506A0(u32 *out, Q5sSwanFlag_Handle *h);
extern void ts4_get_u32_off0_8822AFE8(Q5sSwanFlag_Handle *h, const u32 *v);

static __inline u8 q5s_swan_flag_ref_null(const Q5sSwanFlag_Handle *h)
{
    return (long)h->svc == 0 || h->id == 0xFFFFF;
}

static __inline u8 q5s_swan_flag_null(const Q5sSwanFlag_Handle *h)
{
    return h->svc == 0 || h->id == 0xFFFFF;
}

void ts4_swan_set_enabled_886E7CC8(Q5sSwanFlag_Self *self, u8 enabled)
{
    Q5sSwanFlag_Handle chain;
    Q5sSwanFlag_Handle value;
    Q5sSwanFlag_Handle cur;
    Q5sSwanFlag_Handle tmp;
    u32 k1, k2, k3;

    self->enabled = enabled;
    self->peer->enabled = enabled;
    if (q5s_swan_flag_ref_null(&self->handle))
        return;
    k1 = 0xE3727B2D;
    ts4_handle_forward_88610A48(&chain, &self->handle, &k1);
    k2 = 0x64A3FDE0;
    ts4_handle_forward_88150770(&value, &self->handle, &k2);
    {
        u32 v = Q5S_SWAN_FLAG_MASK(self->enabled);
        ts4_get_u32_off0_8822AFE8(&value, &v);
    }
    if (q5s_swan_flag_null(&chain))
        return;
    ts4_handle_forward0_88610AC8(&cur, &chain);
    while (!q5s_swan_flag_null(&cur)) {
        u32 type;
        if (*ts4_handle_release_881506A0(&type, &cur) == 0x6C246CFD) {
            Q5sSwanFlag_Handle h;
            k3 = 0x64A3FDE0;
            ts4_handle_forward_88150770(&h, &cur, &k3);
            {
                u8 e = self->enabled;
                *h.svc->vt->value(h.svc, &h, h.id, 4) = Q5S_SWAN_FLAG_MASK(e);
            }
        }
        cur = *ts4_handle_forward0_88610948(&tmp, &cur);
    }
}
