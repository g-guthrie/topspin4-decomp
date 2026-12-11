/* Swing_DLL.xex 0x881B3268: typed stream read of a 12-byte handle {obj, id, serial}: when the span
   at the reader position cannot be mapped (stream slot 0x30), read through slot 0x38 into a local
   that starts as the null handle {0, 0xFFFFF, 0}; otherwise map 12 bytes (slot 0x24) and copy. */
typedef unsigned int u32;
typedef unsigned char u8;

extern void *lbl_880F31D8[];

typedef struct EngRdHandle {
    u32 obj;
    u32 id;
    u32 serial;
} EngRdHandle;

struct EngRdStream;
typedef struct EngRdStreamVt {
    void *s[9];
    void *(*map)(struct EngRdStream *, void *, u32, u32);
    void *s2[2];
    u32 (*can_map)(struct EngRdStream *, u32, u32);
    void *s3;
    void (*read)(struct EngRdStream *, void *, u32, void *, u32, void *);
} EngRdStreamVt;
typedef struct EngRdStream { const EngRdStreamVt *vt; } EngRdStream;
typedef struct EngRdReader { EngRdStream *stream; u32 pos; } EngRdReader;

EngRdHandle ts4_reader_read_handle_881B3268(EngRdReader *r)
{
    EngRdHandle value;
    void *tag;
    u8 ok = (u8)r->stream->vt->can_map(r->stream, r->pos, 0x14);
    if (ok == 0) {
        tag = lbl_880F31D8;
        value.obj = 0;
        value.serial = 0;
        value.id = 0xFFFFF;
        r->stream->vt->read(r->stream, r, r->pos, &value, 0xc, &tag);
        return value;
    }
    return *(EngRdHandle *)r->stream->vt->map(r->stream, r, r->pos, 0xc);
}
