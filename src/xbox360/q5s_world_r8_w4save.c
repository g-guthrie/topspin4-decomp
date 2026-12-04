/* World subsystem, round 8 (solver w4): save file copy (LTCG, /Oc). Same classes as 0x888DE520
   (q5s_world_r4_save.c). */
#include "include/ts4/ts4.h"
typedef unsigned int u32;
typedef struct W4File W4File;
typedef struct W4FileOwner W4FileOwner;
typedef struct W4FileRef { W4File *file; } W4FileRef;
typedef struct W4FileVt { void *slot0; void (*read)(W4File *f, void *dst, u32 n); void *slot2[3]; u32 (*size)(W4File *f); } W4FileVt;
struct W4File { W4FileVt *vt; W4FileOwner *owner; char pad[0x14]; void *data; };
typedef struct W4FileOwnerVt { void *slot[0x16]; void (*release)(W4FileOwner *o, W4FileRef *r); } W4FileOwnerVt;
struct W4FileOwner { W4FileOwnerVt *vt; };
typedef struct W4SaveFs W4SaveFs;
typedef struct W4SaveFsVt { void *slot[0xc]; void (*create)(W4FileRef *out, W4SaveFs *fs, Ts4Text *name, u32 size, u32 a, u32 b); } W4SaveFsVt;
struct W4SaveFs { W4SaveFsVt *vt; };
typedef struct W4Store W4Store;
typedef struct W4StoreVt { void *slot[0xa]; void (*open)(W4FileRef *out, W4Store *s, u32 id, u32 a, u32 b); } W4StoreVt;
struct W4Store { W4StoreVt *vt; };
typedef struct W4Globals { char p0[0x224]; W4Store *store; } W4Globals;
extern W4Globals *lbl_88D45B1C;

extern W4SaveFs *ts4_if_call_seq_u32_lbl_88D459E4_8883F238(void);
extern void ts4_format_save_entry_8886B1B0(int pad, char *buf, u32 size, const char *name, u32 a);
extern void ts4_assign_formatted_text(void *dst, void *src);
extern void ts4_destroy_owned_object(char *s);

/* 0x888DE5F8: format the save entry name for the pad, open source record `id` through the store at global+0x224
   (vtable +0x28), create a 0xC00-byte save file of the source's size (fs vtable +0x30), copy the source bytes into
   the new file's data block (source vtable +0x04, size +0x14) and release both handles through their owners. */
void ts4_save_copy_to_file_888DE5F8(int pad, u32 id, const char *name)
{
    W4SaveFs *fs = ts4_if_call_seq_u32_lbl_88D459E4_8883F238();
    W4Store *st;
    W4FileRef src;
    W4FileRef dst;
    Ts4Text text;
    char buf[0x200];
    st = lbl_88D45B1C->store;
    ts4_format_save_entry_8886B1B0(pad, buf, 0x200, name, 0);
    st->vt->open(&src, st, id, 1, 0);
    ts4_assign_formatted_text(&text, buf);
    fs->vt->create(&dst, fs, &text, 0xc00, src.file->vt->size(src.file), 0);
    ts4_destroy_owned_object(text.first);
    {
        W4File *f = src.file;
        void *d = dst.file->data;
        f->vt->read(f, d, f->vt->size(f));
    }
    src.file->owner->vt->release(src.file->owner, &src);
    dst.file->owner->vt->release(dst.file->owner, &dst);
}
