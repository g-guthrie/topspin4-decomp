/* Q5 F1k: Swing_DLL.xex 0x8861AD70 (eng): copy one file between two file systems.
 * Opens *src_name on src_fs (slot 10, mode 1) and dst_name on dst_fs (slot 13, mode 3), allocates a buffer the
 * size of the source (stream slot 5) from the heap lbl_88D45B38 and pumps read (slot 1) / write (slot 4) until the
 * read returns nothing or the source position (slot 6) reaches its size. Returns 1 when every write was complete.
 * The destination is closed through dst_fs slot 14, the source through its owner's slot 22. */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5f1kStream Q5f1kStream;
typedef struct Q5f1kFs Q5f1kFs;
typedef struct Q5f1kStreamVt {
    void *s0;
    int (*read)(Q5f1kStream *self, void *buf, int n);          /* +0x04 */
    void *s8, *sc;
    int (*write)(Q5f1kStream *self, const void *buf, int n);   /* +0x10 */
    int (*size)(Q5f1kStream *self);                            /* +0x14 */
    int (*tell)(Q5f1kStream *self);                            /* +0x18 */
} Q5f1kStreamVt;
struct Q5f1kStream { const Q5f1kStreamVt *vt; Q5f1kFs *owner; };
typedef struct Q5f1kFsVt {
    void *s00[10];
    void (*open_read)(Q5f1kStream **out, Q5f1kFs *self, const char *name, int mode, int flags);   /* +0x28 */
    void *s2c, *s30;
    void (*open_write)(Q5f1kStream **out, Q5f1kFs *self, const char *name, int mode, int flags);  /* +0x34 */
    void (*close_write)(Q5f1kFs *self, Q5f1kStream **s);                                          /* +0x38 */
    void *s3c[7];
    void (*close)(Q5f1kFs *self, Q5f1kStream **s);                                                /* +0x58 */
} Q5f1kFsVt;
struct Q5f1kFs { const Q5f1kFsVt *vt; };
extern void *lbl_88D45B38;
void *ts4_node_dispatch_with_target_88613268(void *heap, int size, int align, int a, int b);
void ts4_registry_dispatch_888860A0(void *p);

u8 ts4_stream_copy_8861AD70(const char **src_name, Q5f1kFs *src_fs, const char *dst_name, Q5f1kFs *dst_fs)
{
    u8 ok = 0;
    Q5f1kStream *in;
    Q5f1kStream *out;
    src_fs->vt->open_read(&in, src_fs, *src_name, 1, 0);
    if (in) {
        dst_fs->vt->open_write(&out, dst_fs, dst_name, 3, 0);
        if (out) {
            int size = in->vt->size(in);
            void *buf = ts4_node_dispatch_with_target_88613268(lbl_88D45B38, size, 1, 0, 0);
            if (buf) {
                int n;
                ok = 1;
                while ((n = in->vt->read(in, buf, size)) > 0) {
                    Q5f1kStream *s;
                    int total;
                    ok &= out->vt->write(out, buf, n) == n;
                    s = in;
                    total = s->vt->size(s);
                    if (s->vt->tell(s) >= total) break;
                }
                ts4_registry_dispatch_888860A0(buf);
            }
            dst_fs->vt->close_write(dst_fs, &out);
        }
        in->owner->vt->close(in->owner, &in);
    }
    return ok;
}
