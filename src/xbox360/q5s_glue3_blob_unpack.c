/* Swing_DLL.xex glue 0x8892DEC8: under the heap scoped lock, allocate a scratch buffer of 20 or 20000
 * 0x1C-byte records (heap flag +0x20), decode the self-relative blob into `out`, and free the buffer.
 * An empty blob (off == -1) just clears the tail of `out`. */
typedef unsigned int u32;
typedef unsigned char u8;
struct GlueLock;
struct GlueLockVt { void (*s0)(struct GlueLock *); void (*lock)(struct GlueLock *); void (*unlock)(struct GlueLock *); };
struct GlueLock { struct GlueLockVt *vt; u32 owner; u32 arg; };
struct GlueHeap { char pad[0x20]; u8 small; };
struct GlueBlob { int off; };
extern struct GlueHeap *lbl_88D45B38;
extern u32 ts4_if_call_seq_fn_88883CD0_8860D5B8(void);
extern struct GlueLock *ts4_call_seq_lbl_880F7AEC_8860D648(struct GlueLock *l, u32 owner);
extern void *ts4_node_dispatch_with_target_88613268(struct GlueHeap *h, u32 n, u32 align, u32 a, u32 b);
extern int ts4_if_call_seq_u32_off4_8892DA90(void *buf, u32 size, char *blob, u32 a3, void *a4);
extern void ts4_registry_dispatch_888860A0(void *p);
extern void ts4_vec28_move_tail_88161540(void *v);

void ts4_glue_blob_unpack_8892DEC8(struct GlueBlob *self, void *out, u32 key)
{
    struct GlueLock lk;
    u32 size;
    void *buf;
    if (self->off != -1) {
    ts4_call_seq_lbl_880F7AEC_8860D648(&lk, lbl_88D45B38 ? ts4_if_call_seq_fn_88883CD0_8860D5B8() : 0);
    lk.vt->lock(&lk);
    size = (lbl_88D45B38->small ? 20 : 20000) * 0x1c;
    buf = ts4_node_dispatch_with_target_88613268(lbl_88D45B38, size, 1, 0, 0);
    ts4_if_call_seq_u32_off4_8892DA90(buf, size, (char *)self + self->off, key, out);
    ts4_registry_dispatch_888860A0(buf);
    lk.vt->unlock(&lk);
    } else {
        ts4_vec28_move_tail_88161540(out);
    }
}
