/* 0x888D1C70: copy three float values (0xB7B2364B, 0xC0B506DD, 0x59BC5767) from one handle to another and,
 * when the object's own handle is bound, publish an id and two flags under a new 0xDA16420F child. */
typedef unsigned int u32;
typedef unsigned char u8;

struct Q5sWorldCopy3_Svc;
typedef struct Q5sWorldCopy3_Handle {
    struct Q5sWorldCopy3_Svc *svc;
    u32 id;
    u32 serial;
} Q5sWorldCopy3_Handle;
typedef struct Q5sWorldCopy3_SvcVt {
    void *s0[10];
    float *(*value)(struct Q5sWorldCopy3_Svc *self, Q5sWorldCopy3_Handle *h, u32 id, u32 size);   /* +0x28 */
} Q5sWorldCopy3_SvcVt;
typedef struct Q5sWorldCopy3_Svc { const Q5sWorldCopy3_SvcVt *vt; } Q5sWorldCopy3_Svc;

typedef struct Q5sWorldCopy3_Self {
    char pad0[0xD8];
    Q5sWorldCopy3_Handle handle;   /* +0xD8 */
} Q5sWorldCopy3_Self;

extern char lbl_880CBA07[];   /* second of two adjacent flag bytes (0x880CBA06, 0x880CBA07) */
extern Q5sWorldCopy3_Handle *ts4_handle_forward_88150770(Q5sWorldCopy3_Handle *out, Q5sWorldCopy3_Handle *src, u32 *key);
extern Q5sWorldCopy3_Handle *ts4_handle_forward_88610778(Q5sWorldCopy3_Handle *out, Q5sWorldCopy3_Handle *src, u32 *key);
extern float ts4_if_get_u32_off0_8816CCE0(Q5sWorldCopy3_Handle *h);
extern Q5sWorldCopy3_Handle *ts4_init_range_and_run_service_8816C8A0(Q5sWorldCopy3_Handle *out, Q5sWorldCopy3_Handle *in, u32 *key);
extern Q5sWorldCopy3_Handle *ts4_init_range_and_run_service_opt_88164450(Q5sWorldCopy3_Handle *out, Q5sWorldCopy3_Handle *in, u32 *key, u32 count);
extern void ts4_get_u32_off0_8822AFE8(Q5sWorldCopy3_Handle *h, const u32 *v);
extern void ts4_clone_byte_with_object_context(Q5sWorldCopy3_Handle *h, const char *value);

static __inline u8 q5s_world_copy3_null(const Q5sWorldCopy3_Handle *h)
{
    return (long)h->svc == 0 || h->id == 0xFFFFF;
}

static __inline void q5s_world_copy3_set(Q5sWorldCopy3_Handle *h, float v)
{
    *h->svc->vt->value(h->svc, h, h->id, 4) = v;
}

void ts4_world_copy_three_and_tag_888D1C70(Q5sWorldCopy3_Self *self, Q5sWorldCopy3_Handle *src,
                                           Q5sWorldCopy3_Handle *dst, u32 id)
{
    u32 k0, k1, k2, k3, k4, k5, k6, k7, k8, k9;
    Q5sWorldCopy3_Handle a;
    Q5sWorldCopy3_Handle b;
    float v;

    k0 = 0xB7B2364B;
    v = ts4_if_get_u32_off0_8816CCE0(ts4_handle_forward_88150770(&a, src, &k0));
    k1 = 0xB7B2364B;
    q5s_world_copy3_set(ts4_handle_forward_88150770(&b, dst, &k1), v);
    k2 = 0xC0B506DD;
    v = ts4_if_get_u32_off0_8816CCE0(ts4_handle_forward_88150770(&b, src, &k2));
    k3 = 0xC0B506DD;
    q5s_world_copy3_set(ts4_handle_forward_88150770(&a, dst, &k3), v);
    k4 = 0x59BC5767;
    v = ts4_if_get_u32_off0_8816CCE0(ts4_handle_forward_88150770(&b, src, &k4));
    k5 = 0x59BC5767;
    q5s_world_copy3_set(ts4_handle_forward_88150770(&a, dst, &k5), v);
    if (!q5s_world_copy3_null(&self->handle)) {
        k6 = 0xDA16420F;
        ts4_handle_forward_88610778(&a, &self->handle, &k6);
        k7 = 0x81180FED;
        ts4_get_u32_off0_8822AFE8(ts4_init_range_and_run_service_8816C8A0(&b, &a, &k7), &id);
        k8 = 0x31CFEB8D;
        ts4_clone_byte_with_object_context(ts4_init_range_and_run_service_opt_88164450(&b, &a, &k8, 0), lbl_880CBA07 - 1);
        k9 = 0xB01F4F95;
        ts4_clone_byte_with_object_context(ts4_init_range_and_run_service_opt_88164450(&b, &a, &k9, 0), lbl_880CBA07);
    }
}
