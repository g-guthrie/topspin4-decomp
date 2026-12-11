/* Swing_DLL.xex 0x888F4EE8 (pub) ts4_profile_internal_lookup: open the pad's save entry (name from
 * 8886B1B0 with lbl_880D1CE0, file-system vslot 10, size 0xC00); when the file exists, load it into a
 * stack container, decrement the byte counter at root(0)+0x7C if non-zero and report whether it reached
 * zero, rewind the file, write the container back, clear it, release the file through its owner and
 * destroy the container. Returns 0 when the file is missing. Plain route. */
typedef unsigned int u32;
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
typedef struct Factory Factory;
typedef struct FactoryVt { void *slot[19]; u8 *(*root)(Factory *f, u32 index); } FactoryVt;
struct Factory { FactoryVt *vt; u32 body[0x17]; };
extern const char lbl_880D1CE0[];
extern void ts4_format_save_entry_8886B1B0(int pad, char *buf, u32 size, const char *name, u32 a);
extern Fs *ts4_if_call_seq_u32_lbl_88D459E4_8883F238(void);
extern void ts4_call_seq_fn_88617D88_8892AFF0(Factory *f);
extern void ts4_if_get_u32_off0_8892FE20(Factory *f, File *file, u32 a, u32 b, u32 c, u32 d);
extern void ts4_svc_gate_save_88925640(Factory *f, File *file);
extern void ts4_glue_owner_clear_88929E70(Factory *f);
extern void ts4_loop_call_seq_lbl_880D6268_8892AF80(Factory *f);
int ts4_profile_internal_lookup(int pad);
int ts4_profile_internal_lookup(int pad)
{
    char name[0x200];
    Factory fac;
    FileRef ref;
    int result;
    Fs *fs = ts4_if_call_seq_u32_lbl_88D459E4_8883F238();
    ts4_format_save_entry_8886B1B0(pad, name, 0x200, lbl_880D1CE0, 1);
    fs->vt->open(&ref, fs, name, 0xc00, 0);
    result = 0;
    if (ref.file) {
        u8 *root;
        ts4_call_seq_fn_88617D88_8892AFF0(&fac);
        ts4_if_get_u32_off0_8892FE20(&fac, ref.file, 0, 0, 0, 0);
        root = fac.vt->root(&fac, 0);
        if (root[0x7c]) {
            root[0x7c]--;
            result = root[0x7c] == 0;
        }
        ref.file->vt->seek(ref.file, 0, 2);
        ts4_svc_gate_save_88925640(&fac, ref.file);
        ts4_glue_owner_clear_88929E70(&fac);
        ref.file->owner->vt->release(ref.file->owner, &ref);
        ts4_loop_call_seq_lbl_880D6268_8892AF80(&fac);
    }
    return result;
}
