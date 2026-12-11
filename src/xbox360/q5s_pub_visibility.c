/*
 * Top Spin 4 (Xbox 360, Swing_DLL.xex): XData visibility publisher (q5s pub).
 * Route: LTCG (/Oc). Spec: work/specs/Q5S/q5s_pub_visibility.json.
 */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sPubXdOut { void *node; u32 offset; u32 extra; } Q5sPubXdOut;
typedef struct Q5sPubVisOwner { u8 pad00[0x64]; Q5sPubXdOut data; } Q5sPubVisOwner;

extern const char lbl_880DAAB0[];
extern const u8 lbl_880CBA07;
extern void ts4_if_set_u32_off0_8862C0E8(Q5sPubXdOut *out, const char *path);
extern Q5sPubXdOut *ts4_handle_forward_88150770(Q5sPubXdOut *out, Q5sPubXdOut *in, u32 *key);
extern void ts4_handle_forward_88610778(Q5sPubXdOut *out, Q5sPubXdOut *in, u32 *key);
extern void *ts4_init_range_and_run_service_opt_88164450(Q5sPubXdOut *out, Q5sPubXdOut *in, u32 *key, u32 count);
extern void ts4_clone_byte_with_object_context(Q5sPubXdOut *h, const u8 *value);

static u8 q5s_pub_xd_null(const Q5sPubXdOut *h) { return h->node == 0 || h->offset == 0xFFFFFu; }

/* Swing_DLL.xex 0x888E1380: write `visible` to field 0xF40CCD04 under the path at lbl_880DAAB0, then reset the
 * 0xD91411DA and 0xB01F4F95 bytes of the owner's 0x7C78B5F5 child from lbl_880CBA07. */
void ts4_pub_set_visible_888E1380(Q5sPubVisOwner *o, u8 visible)
{
    Q5sPubXdOut root;
    Q5sPubXdOut h;
    Q5sPubXdOut c;
    u32 k1, k2, k3, k4;
    Q5sPubXdOut *p;
    ts4_if_set_u32_off0_8862C0E8(&root, lbl_880DAAB0);
    if (q5s_pub_xd_null(&root))
        return;
    k1 = 0xF40CCD04u;
    ts4_handle_forward_88150770(&h, &root, &k1);
    if (q5s_pub_xd_null(&h))
        return;
    ts4_clone_byte_with_object_context(&h, &visible);
    k2 = 0x7C78B5F5u;
    ts4_handle_forward_88610778(&c, &o->data, &k2);
    { Q5sPubXdOut tmp;
    k3 = 0xD91411DAu;
    p = (Q5sPubXdOut *)ts4_init_range_and_run_service_opt_88164450(&tmp, &c, &k3, 0);
    ts4_clone_byte_with_object_context(p, &lbl_880CBA07); }
    { Q5sPubXdOut tmp;
    k4 = 0xB01F4F95u;
    p = (Q5sPubXdOut *)ts4_init_range_and_run_service_opt_88164450(&tmp, &c, &k4, 0);
    ts4_clone_byte_with_object_context(p, &lbl_880CBA07); }
}
