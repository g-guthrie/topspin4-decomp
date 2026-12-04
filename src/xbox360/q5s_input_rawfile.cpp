/* Input/IO: the raw win32 file system creates files through the platform file api table
 * (Swing_DLL.xex). The api table is the engine's (+0x2cc, +0x2af0) or the default
 * lbl_88C6BE68; slot +0x10 is CreateFile. */
typedef unsigned int u32;

struct Q5sFileApi {
    char pad0[0x10];
    void *(*create)(const char *name, u32 access, u32 share, void *sec, u32 disposition,
                    u32 attrs, void *tmpl);
};
struct Q5sRawEngine { char pad[0x2cc]; char *platform; };
struct Q5sRawStream { char pad[0x1c]; char name[0x200]; };

extern "C" {
extern Q5sRawEngine *lbl_88D45B1C;
extern Q5sFileApi lbl_88C6BE68;
}

struct Q5sRawFs;
extern "C" Q5sRawStream *ts4_if_call_seq_u32_lbl_88D45B38_881A6200(Q5sRawFs *const *fs, const int *mode,
                                                                   const int *flags, void *const *handle);

struct Q5sRawRef {
    Q5sRawStream *stream;
    Q5sRawRef() : stream(0) {}
};

static __inline Q5sFileApi *q5s_file_api(void)
{
    char *p = lbl_88D45B1C->platform;
    return !p ? &lbl_88C6BE68 : (Q5sFileApi *)(p + 0x2af0);
}

struct Q5sRawFs {
    Q5sRawRef Create(int mode, const char *name, int flags);
};

/* 0x888861A0 (0xFC): create `name` (CREATE_ALWAYS, normal attributes) with read/write
 * access from flags bits 0/1; on success wrap the handle in a new stream and keep a
 * copy of the name (0x1ff chars max) in it. */
Q5sRawRef Q5sRawFs::Create(int mode, const char *name, int flags)
{
    Q5sRawRef r;
    u32 access = 0;
    if (flags & 1)
        access = 0x80000000;
    if (flags & 2)
        access |= 0x40000000;
    void *h = q5s_file_api()->create(name, access, 0, 0, 2, 0x80, 0);
    if (h != (void *)-1) {
        Q5sRawFs *self = this;
        r.stream = ts4_if_call_seq_u32_lbl_88D45B38_881A6200(&self, &mode, &flags, &h);
        char *d = r.stream->name;
        char *e = d + 0x1ff;
        for (; d != e && *name; d++, name++)
            *d = *name;
        *d = 0;
    }
    return r;
}
