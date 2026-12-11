/* Swing_DLL.xex glue 0x889B2A28: erase the first 24-byte request with the given id (STLport erase:
 * counted copy loop), and when the vector becomes empty clear the pending flag and release the busy target.
 * LTCG route: --include ts4_if_call_seq_u32_off0_8864BC08 --context fk_019.c --context pp1_pool_primer.c. */
typedef unsigned int u32;
typedef unsigned char u8;
struct GlueReq24 { int id; u32 w[5]; };
struct GlueReqVec { GlueReq24 *first; GlueReq24 *last; GlueReq24 *end; };
struct GlueReqTarget { char pad[0x234]; u8 busy; };
struct GlueReqOwner {
    char pad00[0xa4];
    GlueReqTarget *target;   /* +0xA4 */
    char pada8[0xc8 - 0xa8];
    int state;               /* +0xC8 */
    char padcc[0x114 - 0xcc];
    u8 pending;              /* +0x114 */
    char pad115[0x158 - 0x115];
    GlueReqVec reqs;         /* +0x158 */
};
extern "C" int ts4_if_call_seq_u32_off0_8864BC08(void *);

static inline GlueReq24 *req_copy(GlueReq24 *first, GlueReq24 *last, GlueReq24 *dest)
{
    for (int n = last - first; n > 0; --n) {
        *dest = *first;
        ++first;
        ++dest;
    }
    return dest;
}
static inline void req_erase(GlueReqVec *v, GlueReq24 *it)
{
    if (it + 1 != v->last)
        req_copy(it + 1, v->last, it);
    --v->last;
}

extern "C" void ts4_glue_request_remove_889B2A28(GlueReqOwner *self, int id)
{
    GlueReqVec *v = &self->reqs;
    GlueReq24 *end = self->reqs.last;
    GlueReq24 *it = self->reqs.first;
    for (; it != end; ++it) {
        if (it->id == id) {
            req_erase(v, it);
            break;
        }
    }
    if (v->first == v->last) {
        self->pending = 0;
        if (self->state == 2) {
            GlueReqTarget *t = self->target;
            ts4_if_call_seq_u32_off0_8864BC08(t);
            t->busy = 0;
        }
        self->state = 0;
    }
}
