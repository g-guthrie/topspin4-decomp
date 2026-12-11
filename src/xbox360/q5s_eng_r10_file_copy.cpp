/* eng r10: 0x8861AF28 copies one file to another through the file system object: open the source
   (slot 0x28) and the destination (slot 0x34), then read/write in chunks of the given size (the
   source size when -1) until the read position reaches the size. Returns whether every write was
   complete. */
typedef unsigned int u32;

struct Q5sEngFcSys;
struct Q5sEngFcRef;
struct Q5sEngFcFile {
    virtual void v00();
    virtual int read(void *buf, int n);          /* +0x04 */
    virtual void v08();
    virtual void v0c();
    virtual int write(const void *buf, int n);   /* +0x10 */
    virtual int size();                          /* +0x14 */
    virtual int tell();                          /* +0x18 */
    Q5sEngFcSys *owner;                          /* +0x04 */
};
struct Q5sEngFcRef {
    Q5sEngFcFile *file;
    Q5sEngFcRef() : file(0) {}
    Q5sEngFcRef(const Q5sEngFcRef &o) : file(o.file) {}   /* non-trivial: returned through a hidden pointer */
    inline void release();
};
struct Q5sEngFcSys {
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
    virtual void v20(); virtual void v24();
    virtual Q5sEngFcRef open(u32 name, int mode, int flags);      /* +0x28 */
    virtual void v2c(); virtual void v30();
    virtual Q5sEngFcRef create(u32 name, int mode, int flags);    /* +0x34 */
    virtual void v38(); virtual void v3c(); virtual void v40(); virtual void v44();
    virtual void v48(); virtual void v4c(); virtual void v50(); virtual void v54();
    virtual void close(Q5sEngFcRef *ref);                         /* +0x58 */
};
inline void Q5sEngFcRef::release()
{
    file->owner->close(this);
}

extern "C" {
extern void *lbl_88D45B38;
void *ts4_node_dispatch_with_target_88613268(void *heap, u32 size, int align, int flags, int tag);
void ts4_registry_dispatch_888860A0(void *p);
}

extern "C" bool ts4_file_copy_8861AF28(Q5sEngFcSys *self, const u32 *src, u32 dst, int chunk)
{
    bool ok = false;
    Q5sEngFcRef in = self->open(*src, 1, 0);
    if (in.file) {
        Q5sEngFcRef out = self->create(dst, 3, 0);
        if (out.file) {
            if (chunk == -1)
                chunk = in.file->size();
            void *buf = ts4_node_dispatch_with_target_88613268(lbl_88D45B38, (u32)chunk, 1, 0, 0);
            if (buf) {
                int n;
                ok = true;
                while ((n = in.file->read(buf, chunk)) > 0) {
                    ok &= out.file->write(buf, n) == n;
                    Q5sEngFcFile *f = in.file;
                    int size = f->size();
                    if (f->tell() >= size)
                        break;
                }
                ts4_registry_dispatch_888860A0(buf);
            }
            out.release();
        }
        in.release();
    }
    return ok;
}
