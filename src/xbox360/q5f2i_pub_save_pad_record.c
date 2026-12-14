#include "host_compat.h"
/* Swing_DLL.xex 0x888F5BE8 (pub): if the object's vslot 27 accepts the current pad (blob +0xC), open the
 * pad's save entry, load it into a stack container, copy the blob's current record (base + 0x190) into the
 * pad's record slot (base + pad * 0x64, pad < 7, else null) and into the container root, then rewind,
 * write back, clear, release the file and destroy the container. Plain route.
 * Codegen note: the record base is self-relative (blob + blob->off); writing `self->blob` in each accessor
 * call keeps one pointer load but two loads of blob->off (a local `b = self->blob` folds them). */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct File File;
typedef struct Blob { u32 off; } Blob;
typedef struct Self Self;
typedef struct SelfVt { void *slot[27]; u8 (*can_save)(Self *s, u32 pad); } SelfVt;
typedef struct Ctx { u32 p0[3]; u32 pad; } Ctx;
struct Self { SelfVt *vt; u32 p4[9]; Blob *blob; };
extern void ts4_rec_copy_88187900(void *a, void *b);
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
TS4_UNUSED_HELPER static __inline char *get(Blob *b, u32 i) { if (i < 7) return (char *)b + i * 0x64 + b->off; return 0; }
static __inline char *base(Blob *b) { return (char *)b + b->off; }
static __inline char *get4(Blob *b, u32 i) { char *r = 0; if (i < 7) r = base(b) + i * 0x64; return r; }
void ts4_pub_save_pad_record_888F5BE8(Self *self);
void ts4_pub_save_pad_record_888F5BE8(Self *self)
{
    char name[0x200];
    Factory fac;
    FileRef ref;
    u32 pad = ((Ctx *)self->blob)->pad;
    if (self->vt->can_save(self, pad)) {
        Fs *fs = ts4_if_call_seq_u32_lbl_88D459E4_8883F238();
        ts4_format_save_entry_8886B1B0(pad, name, 0x200, lbl_880D1CE0, 1);
        fs->vt->open(&ref, fs, name, 0xc00, 0);
        if (ref.file) {
            u8 *root;
            char *cur;
            ts4_call_seq_fn_88617D88_8892AFF0(&fac);
            ts4_if_get_u32_off0_8892FE20(&fac, ref.file, 0, 0, 0, 0);
            root = fac.vt->root(&fac, 0);
            cur = base(self->blob) + 0x190;
            ts4_rec_copy_88187900(get4(self->blob, pad), cur);
            ts4_rec_copy_88187900(root, cur);
            ref.file->vt->seek(ref.file, 0, 2);
            ts4_svc_gate_save_88925640(&fac, ref.file);
            ts4_glue_owner_clear_88929E70(&fac);
            ref.file->owner->vt->release(ref.file->owner, &ref);
            ts4_loop_call_seq_lbl_880D6268_8892AF80(&fac);
        }
    }
}
