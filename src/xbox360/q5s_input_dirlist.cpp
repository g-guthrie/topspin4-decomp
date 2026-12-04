/* Input/IO: directory listing of the raw win32 file system (Swing_DLL.xex).
 * fn_8857C3D8 / ts4_if_call_seq_fn_885844E8_8857C468 / ts4_if_get_u32_lbl_88C32048_8857A1E0 are
 * FindFirstFile / FindNextFile / FindClose; entries are {kind (1 dir, 2 file), name[260], size}. */
typedef unsigned int u32;

struct Q5sFindData {
    u32 attrs;
    char pad4[0x1c];
    u32 size_low;
    char pad24[8];
    char name[0x104];
    char alt[14];
};
struct Q5sDirEntry {
    int kind;
    char name[0x104];
    u32 size;
};
struct Q5sDirList { Q5sDirEntry *begin; Q5sDirEntry *end; };

extern "C" {
int fn_8857C3D8(const char *pattern, Q5sFindData *fd);
int ts4_if_call_seq_fn_885844E8_8857C468(int h, Q5sFindData *fd);
void ts4_if_get_u32_lbl_88C32048_8857A1E0(int h);
void ts4_vector_push_back_copy_881A58D0(Q5sDirList *v, const Q5sDirEntry *e);
}

struct Q5sDirFs {
    bool List(const char *pattern, Q5sDirList *out);
};

static __inline void q5s_copy_name(char *d, const char *s)
{
    char *e = d + 0x103;
    for (; d != e && *s; d++, s++)
        *d = *s;
    *d = 0;
}

/* 0x88886A18 (0x108): append every match of `pattern` to `out`; true when `out` is not empty. */
bool Q5sDirFs::List(const char *pattern, Q5sDirList *out)
{
    Q5sDirEntry file;
    Q5sDirEntry dir;
    Q5sFindData fd;
    int h = fn_8857C3D8(pattern, &fd);
    if (h != -1) {
        do {
            if (fd.attrs & 0x10) {
                dir.kind = 1;
                dir.size = 0;
                q5s_copy_name(dir.name, fd.name);
                ts4_vector_push_back_copy_881A58D0(out, &dir);
            } else {
                file.kind = 2;
                file.size = fd.size_low;
                q5s_copy_name(file.name, fd.name);
                ts4_vector_push_back_copy_881A58D0(out, &file);
            }
        } while (ts4_if_call_seq_fn_885844E8_8857C468(h, &fd));
        ts4_if_get_u32_lbl_88C32048_8857A1E0(h);
    }
    return out->begin != out->end;
}
