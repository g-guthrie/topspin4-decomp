/* 0x888DE520: create the pad's blank save file: format the save entry name (lbl_880D1EF4) for the pad, ask the save
   file system (vtable +0x30) for a 0xC00-byte file, zero its data block (size from file vtable +0x14) and release the
   handle through the file's owner (vtable +0x58). */
#include "include/ts4/ts4.h"
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5W4File Q5W4File;
typedef struct Q5W4FileOwner Q5W4FileOwner;
typedef struct Q5W4FileRef { Q5W4File *file; } Q5W4FileRef;
typedef struct Q5W4FileVt { void *slot[5]; u32 (*size)(Q5W4File *f); } Q5W4FileVt;
struct Q5W4File { Q5W4FileVt *vt; Q5W4FileOwner *owner; char pad[0x14]; void *data; };
typedef struct Q5W4FileOwnerVt { void *slot[0x16]; void (*release)(Q5W4FileOwner *o, Q5W4FileRef *r); } Q5W4FileOwnerVt;
struct Q5W4FileOwner { Q5W4FileOwnerVt *vt; };
typedef struct Q5W4SaveFs Q5W4SaveFs;
typedef struct Q5W4SaveFsVt { void *slot[0xc]; void (*create)(Q5W4FileRef *out, Q5W4SaveFs *fs, Ts4Text *name, u32 size, u32 a, u32 b); } Q5W4SaveFsVt;
struct Q5W4SaveFs { Q5W4SaveFsVt *vt; };

extern Q5W4SaveFs *ts4_if_call_seq_u32_lbl_88D459E4_8883F238(void);
extern void ts4_format_save_entry_8886B1B0(int pad, char *buf, u32 size, const char *name, u32 a);
extern void ts4_assign_formatted_text(void *dst, void *src);
extern void ts4_destroy_owned_object(char *s);
extern void *ts4_memset(void *d, int v, u32 n);
extern const char lbl_880D1EF4[];

void ts4_save_create_blank_888DE520(int pad)
{
    Q5W4SaveFs *fs = ts4_if_call_seq_u32_lbl_88D459E4_8883F238();
    Q5W4FileRef ref;
    Ts4Text name;
    char buf[0x200];
    ts4_format_save_entry_8886B1B0(pad, buf, 0x200, lbl_880D1EF4, 0);
    ts4_assign_formatted_text(&name, buf);
    fs->vt->create(&ref, fs, &name, 0xc00, 0xa0, 0);
    ts4_destroy_owned_object(name.first);
    {
        Q5W4File *f = ref.file;
        void *data = f->data;
        ts4_memset(data, 0, f->vt->size(f));
    }
    ref.file->owner->vt->release(ref.file->owner, &ref);
}
