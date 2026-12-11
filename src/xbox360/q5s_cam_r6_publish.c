/*
 * cam: camera state XData publisher (Swing_DLL.xex 0x888B1860).
 * Route: LTCG (/Oc). Spec: work/specs/Q5S/q5s_cam_r6_publish.json.
 * ts4_get_u32_off0_88177A68 is used here as a u16 setter (value passed by pointer).
 */
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef struct CamXRef { void *node; u32 offset; u32 extra; } CamXRef;
typedef struct CamMgr { u8 pad00[0x74]; CamXRef data; } CamMgr;
extern CamMgr *lbl_88D45964;
extern CamXRef *ts4_handle_forward_88610778(CamXRef *out, CamXRef *in, u32 *key);
extern CamXRef *ts4_init_range_and_run_service_opt_88164450(CamXRef *out, CamXRef *in, u32 *key, u32 count);
extern CamXRef *ts4_init_range_and_run_service_88188950(CamXRef *out, CamXRef *in, u32 *key);
extern void ts4_clone_byte_with_object_context(CamXRef *h, const u8 *value);
extern void ts4_get_u32_off0_88177A68(CamXRef *h, const u16 *value);

static u8 cam_xd_null(const CamXRef *h) { return h->node == 0 || h->offset == 0xFFFFFu; }

/* 0x888B1860: publish {on (0xEAE67F2F), a (0x6C04379A), b (0x67912CC8)} under child 0x9238A82E of the camera manager data. */
void ts4_cam_publish_state_888B1860(void *self, u8 on, u16 a, u16 b)
{
    CamXRef h;
    CamXRef c;
    CamXRef tmp;
    u32 k1, k2, k3, k4;
    (void)self;
    h = lbl_88D45964->data;
    if (cam_xd_null(&h))
        return;
    k1 = 0x9238A82Eu;
    ts4_handle_forward_88610778(&c, &h, &k1);
    k2 = 0xEAE67F2Fu;
    ts4_clone_byte_with_object_context(ts4_init_range_and_run_service_opt_88164450(&tmp, &c, &k2, 0), &on);
    k3 = 0x6C04379Au;
    ts4_get_u32_off0_88177A68(ts4_init_range_and_run_service_88188950(&tmp, &c, &k3), &a);
    k4 = 0x67912CC8u;
    ts4_get_u32_off0_88177A68(ts4_init_range_and_run_service_88188950(&tmp, &c, &k4), &b);
}
