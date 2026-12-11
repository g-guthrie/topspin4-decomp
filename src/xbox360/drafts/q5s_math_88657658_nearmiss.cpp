/* nearmiss: 25 off (perm_auto best); blocker: store scheduling of the header fields after the time call
 * ts4_call_seq_fn_885820B0_88885308. That callee is only a generated placeholder (fam4_v_001.c), so the real type
 * of the time record it fills (field widths/order) is unknown; the target interleaves the t.* loads with the h.*
 * stores in an order no u32-field variant reproduces. Odds improve once 0x88885308 is reconstructed with its type. */
/* 0x88657658: write a 0x14-byte dump header (magic, count/version, platform 0xC89FA93B, date) to the stream. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

struct DumpMagic { u32 magic; u8 version; };
extern "C" DumpMagic lbl_880C8F20;

struct DumpTime {
    u32 year, month, dow, day, hour, minute, second, ms;
    DumpTime() { year = 0; month = 0; dow = 0; day = 0; hour = 0; minute = 0; second = 0; ms = 0; }
};
extern "C" void ts4_call_seq_fn_885820B0_88885308(DumpTime *t);

struct DumpHeader {
    u32 magic;
    union { u32 count; u8 version; } v;
    u32 platform;
    u16 year; u8 month, day, hour, minute; u16 reserved;
    DumpHeader() { platform = 0; year = 0; month = 0; day = 0; hour = 0; minute = 0; reserved = 0; }
};

struct DumpStream;
struct DumpStreamVt { void *s0, *s1, *s2, *s3; void (*write)(DumpStream *s, const void *p, u32 n); };
struct DumpStream { DumpStreamVt *vt; };

struct DumpFile {
    char pad0[0x14];
    u32 written;
    char pad18[4];
    DumpStream *stream;
    u32 count;
};

extern "C" void dump_write_header_88657658(DumpFile *f)
{
    DumpHeader h;
    h.magic = lbl_880C8F20.magic;
    h.v.count = f->count;
    h.v.version = lbl_880C8F20.version;
    DumpTime t;
    ts4_call_seq_fn_885820B0_88885308(&t);
    h.platform = 0xC89FA93B;
    h.reserved = 0;
    h.year = (u16)t.year;
    h.month = (u8)t.month;
    h.hour = (u8)t.hour;
    h.day = (u8)t.day;
    { u8 t954 = (u8)t.minute; h.minute = t954; }
    f->stream->vt->write(f->stream, &h, sizeof(h));
    f->written += sizeof(h);
}
