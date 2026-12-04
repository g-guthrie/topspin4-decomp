/* Input/UI: publish and clear a pending byte buffer through the XData tree (Swing_DLL.xex 0x88911A00).
 * XData handle calls follow q5s_engb_xdata_publish.cpp: a 12-byte handle {node, offset (0xFFFFF = none),
 * extra}; node virtual slot 10 sets the "dirty" flag, slot 11 copies n bytes. */
typedef unsigned int u32;
typedef unsigned char u8;

struct Q5sXdOut;
struct Q5sXdNode {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05();
    virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void set_flag(Q5sXdOut *h, u32 a, int on);
    virtual void set_bytes(Q5sXdOut *h, u32 a, const void *s, u32 n);
};
struct Q5sXdOut {
    Q5sXdNode *f0; u32 f4, f8;
    bool IsNull() const { return f0 == 0 || f4 == 0xFFFFF; }
};
struct Q5sXdIn { void *svc; u32 tag; };

struct Q5sXdBuffer {
    char pad[0x38];
    Q5sXdOut root;      /* +0x38 */
    u32 f44;
    u32 used;           /* +0x48 */
    u32 count;          /* +0x4C */
    u8 *data;           /* +0x50 */
    u32 size;           /* +0x54 */
};

extern "C" const u8 lbl_880CBA47[];
extern "C" void ts4_handle_forward_88610778(Q5sXdOut *out, Q5sXdOut *in, u32 *key);
extern "C" Q5sXdOut *ts4_init_range_and_run_service_opt_88176F70(Q5sXdOut *out, Q5sXdIn *in, u32 *key, u32 count);
extern "C" Q5sXdOut *ts4_init_range_and_run_service_opt_881644F0(Q5sXdOut *out, Q5sXdIn *in, u32 *key, u32 count);
extern "C" Q5sXdOut *ts4_init_range_and_run_service_opt_88164450(Q5sXdOut *out, Q5sXdIn *in, u32 *key, u32 count);
extern "C" void ts4_clone_byte_with_object_context(Q5sXdOut *p, const u8 *src);
extern "C" void ts4_get_u32_off0_8822AFE8(Q5sXdOut *p, const void *src);
#ifdef _MSC_VER
extern "C" void *memset(void *p, int c, unsigned int n);
#else
#include <string.h>
#endif

/* 0x88911A00 (0x170): when bytes are pending and the root handle 0x8DCB1136 resolves, write them under
 * 0x36F6F5C4, the count under 0x57F28B54 and a flag byte under 0xEE3FCD0D; then clear the buffer. */
extern "C" void ts4_xdata_flush_buffer_88911A00(Q5sXdBuffer *b)
{
    u32 k1, k2, k3, n, k5;
    Q5sXdOut x, h, t1, t2;
    if (b->count > 0) {
        k1 = 0x8DCB1136u;
        ts4_handle_forward_88610778(&h, &b->root, &k1);
        if (!h.IsNull()) {
            k2 = 0x36F6F5C4u;
            ts4_init_range_and_run_service_opt_88176F70(&x, (Q5sXdIn *)&h, &k2, b->count);
            x.f0->set_bytes(&x, x.f4, b->data, b->count);
            x.f0->set_flag(&x, x.f4, 1);
            k3 = 0x57F28B54u;
            ts4_init_range_and_run_service_opt_881644F0(&t1, (Q5sXdIn *)&h, &k3, 0);
            n = b->count;
            ts4_get_u32_off0_8822AFE8(&t1, &n);
            k5 = 0xEE3FCD0Du;
            ts4_init_range_and_run_service_opt_88164450(&t2, (Q5sXdIn *)&h, &k5, 0);
            ts4_clone_byte_with_object_context(&t2, lbl_880CBA47);
        }
        memset(b->data, 0, b->size);
        b->count = 0;
        b->used = 0;
    }
}
