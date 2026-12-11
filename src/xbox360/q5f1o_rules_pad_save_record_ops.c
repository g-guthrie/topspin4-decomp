/* Swing_DLL.xex 0x8886B388 / 0x8886B230 (rules): script-facing operations on a pad's save entry.
 * Both open the pad's save file, load it into a stack container and take the container root:
 *   0x8886B388 resets the root's counters to their defaults;
 *   0x8886B230 (only for a signed-in pad) consumes one unit of the root's +0x7d counter and
 *              returns true when that was the last one.
 * Then rewind, write back, clear, release the file and destroy the container. Plain route.
 * Sibling of ts4_pub_save_pad_record_888F5BE8. Names kept as fn_: both have script-thunk callers. */
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef struct File File;
typedef struct FileRef { File *file; u32 pad[3]; } FileRef;
typedef struct Owner Owner;
typedef struct OwnerVt { void *slot[22]; void (*release)(Owner *o, FileRef *ref); } OwnerVt;
struct Owner { OwnerVt *vt; };
typedef struct FileVt { void *slot[7]; void (*seek)(File *f, u32 pos, u32 whence); } FileVt;
struct File { FileVt *vt; Owner *owner; };
typedef struct Fs Fs;
typedef struct FsVt { void *slot[10]; FileRef *(*open)(FileRef *out, Fs *fs, const char *name, u32 size, u32 a); } FsVt;
struct Fs { FsVt *vt; };
typedef struct Root {
    u8 p0[0x70];
    u8 b70, b71, b72, b73;
    u16 h74;
    u8 b76, b77, b78, b79;
    u8 p7a[3];
    u8 left;
} Root;
typedef struct Factory Factory;
typedef struct FactoryVt { void *slot[19]; Root *(*root)(Factory *f, u32 index); } FactoryVt;
struct Factory { FactoryVt *vt; u32 body[0x17]; };
extern const char lbl_880D1CE0[];
extern void ts4_format_save_entry_8886B1B0(int pad, char *buf, u32 size, const char *name, u32 a);
extern Fs *ts4_if_call_seq_u32_lbl_88D459E4_8883F238(void);
extern u8 ts4_pad_signed_in_not_flagged_88867310(int pad);
extern void ts4_call_seq_fn_88617D88_8892AFF0(Factory *f);
extern void ts4_if_get_u32_off0_8892FE20(Factory *f, File *file, u32 a, u32 b, u32 c, u32 d);
extern void ts4_svc_gate_save_88925640(Factory *f, File *file);
extern void ts4_glue_owner_clear_88929E70(Factory *f);
extern void ts4_loop_call_seq_lbl_880D6268_8892AF80(Factory *f);
void fn_8886B388(int pad);
u8 fn_8886B230(int pad);

void fn_8886B388(int pad)
{
    char name[0x200];
    Factory fac;
    FileRef ref;
    Fs *fs = ts4_if_call_seq_u32_lbl_88D459E4_8883F238();
    ts4_format_save_entry_8886B1B0(pad, name, 0x200, lbl_880D1CE0, 1);
    fs->vt->open(&ref, fs, name, 0xc00, 0);
    if (ref.file) {
        Root *root;
        ts4_call_seq_fn_88617D88_8892AFF0(&fac);
        ts4_if_get_u32_off0_8892FE20(&fac, ref.file, 0, 0, 0, 0);
        root = fac.vt->root(&fac, 0);
        root->b72 = 10;
        root->b70 = 15;
        root->b71 = 15;
        root->h74 = 20;
        root->b77 = 10;
        root->b78 = 10;
        root->b79 = 10;
        ref.file->vt->seek(ref.file, 0, 2);
        ts4_svc_gate_save_88925640(&fac, ref.file);
        ts4_glue_owner_clear_88929E70(&fac);
        ref.file->owner->vt->release(ref.file->owner, &ref);
        ts4_loop_call_seq_lbl_880D6268_8892AF80(&fac);
    }
}

u8 fn_8886B230(int pad)
{
    char name[0x200];
    Factory fac;
    FileRef ref;
    Fs *fs;
    u8 last;
    if (!ts4_pad_signed_in_not_flagged_88867310(pad))
        return 0;
    fs = ts4_if_call_seq_u32_lbl_88D459E4_8883F238();
    ts4_format_save_entry_8886B1B0(pad, name, 0x200, lbl_880D1CE0, 1);
    fs->vt->open(&ref, fs, name, 0xc00, 0);
    last = 0;
    if (ref.file) {
        Root *root;
        ts4_call_seq_fn_88617D88_8892AFF0(&fac);
        ts4_if_get_u32_off0_8892FE20(&fac, ref.file, 0, 0, 0, 0);
        root = fac.vt->root(&fac, 0);
        if (root->left) {
            root->left--;
            last = root->left == 0;
        }
        ref.file->vt->seek(ref.file, 0, 2);
        ts4_svc_gate_save_88925640(&fac, ref.file);
        ts4_glue_owner_clear_88929E70(&fac);
        ref.file->owner->vt->release(ref.file->owner, &ref);
        ts4_loop_call_seq_lbl_880D6268_8892AF80(&fac);
    }
    return last;
}
