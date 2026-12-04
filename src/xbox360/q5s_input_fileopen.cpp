/* Input/IO: the save-device file system opens physical files as CFileStreamWin32 (Swing_DLL.xex).
 * The file system keeps its path prefix at +0x24; fn_8857B388 runs a platform check on
 * prefix + base name first, and only a zero result opens the stream. */
typedef unsigned int u32;

extern "C" {
extern u32 lbl_88C6A45C;
extern char lbl_88D41E28[];
extern void *lbl_88D45B38;
int fn_8857B388(u32 a, const char *prefix, const char *name, int mode, int e, int f, int g);
void *ts4_node_dispatch_default_88613350(void *heap, u32 size);
void *ts4_crt_nh_malloc_88565258(u32 size);
void *ts4_file_stream_win32_ctor_881A5508(void *s, void *fs, const char *path, int flags,
                                         const char **prefix, u32 disposition);
}

struct Q5sStreamRef {
    void *stream;
    Q5sStreamRef() : stream(0) {}
};
struct Q5sPathStr { const char *text; };

static __inline void *q5s_game_alloc(u32 size)
{
    if (!lbl_88D45B38)
        return ts4_crt_nh_malloc_88565258(size);
    return ts4_node_dispatch_default_88613350(lbl_88D45B38, size);
}

struct Q5sFileFs {
    char pad[0x24];
    const char *prefix;
    Q5sStreamRef CreateFile(const Q5sPathStr &path, int flags);
    Q5sStreamRef OpenFile(const char *path, int flags);
};

/* 0x88886760 (0xC0): create a new file (disposition 1) as a 0x18-byte win32 stream. */
Q5sStreamRef Q5sFileFs::CreateFile(const Q5sPathStr &path, int flags)
{
    Q5sStreamRef r;
    if (fn_8857B388(lbl_88C6A45C, prefix, lbl_88D41E28, 2, 0, 0, 0) == 0) {
        void *mem = q5s_game_alloc(0x18);
        r.stream = mem ? ts4_file_stream_win32_ctor_881A5508(mem, this, path.text, flags, &prefix, 1) : 0;
    }
    return r;
}

/* 0x88886820 (0xC0): open an existing file (disposition 3) as a 0x18-byte win32 stream. */
Q5sStreamRef Q5sFileFs::OpenFile(const char *path, int flags)
{
    Q5sStreamRef r;
    if (fn_8857B388(lbl_88C6A45C, prefix, lbl_88D41E28, 3, 0, 0, 0) == 0) {
        void *mem = q5s_game_alloc(0x18);
        r.stream = mem ? ts4_file_stream_win32_ctor_881A5508(mem, this, path, flags, &prefix, 3) : 0;
    }
    return r;
}
